// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
//
// The design: seven tabs, each with a Basic page and named Advanced pages. Everything saves by itself.
// Settings.inl holds what is on the Advanced pages, MenuUi the drawing.
#include "pch.h"
#include "MaraudersMenu.h"
#include "MenuData.h"
#include "MenuUi.h"
#include "PveStore.h"

#include <Config.h>
#include <State.h>
#include <Util.h>

#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>
#include <json.hpp>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <optional>
#include <sstream>
#include <tuple>
#include <type_traits>

namespace Marauders
{
// A value of OptiScaler's settings as a number
template <auto Member> struct Of
{
    static auto& Value() { return Config::Instance()->*Member; }
    using Type = typename std::remove_reference_t<decltype(Config::Instance()->*Member)>::value_type;

    static bool Has() { return Value().has_value(); }

    static double Usual()
    {
        auto copy = Value();
        copy.reset();
        if constexpr (requires { copy.value_or_default(); })
            return static_cast<double>(copy.value_or_default());
        else
            return std::numeric_limits<double>::quiet_NaN();
    }

    static double Get()
    {
        auto& value = Value();
        return value.has_value() ? static_cast<double>(value.value()) : Usual();
    }

    static void Set(double number) { Value() = std::optional<Type>(static_cast<Type>(number)); }
    static void Reset() { Value() = std::optional<Type>(); }

    static constexpr Cfg cfg { &Has, &Get, &Set, &Reset, &Usual };
};

#include "Settings.inl"

using Ui::u;
using Ui::Weight;

// STATE -----------------------------
enum Tab
{
    TabPicture,
    TabRate,
    TabRaid,
    TabCrew,
    TabMap,
    TabDebug,
    TabMenu,
    TabCount,
};

static constexpr const char* kTabNames[TabCount] = { "Graphics",    "Frame rate", "Raid",  "Crew",
                                                     "Map and HUD", "Debug",      "System" };
static constexpr const char* kTabIds[TabCount] = { "picture", "rate", "raid", "crew", "map", "debug", "menu" };

// A change that counts from the next game start
struct Waiting
{
    std::string name;
    std::string from;
    std::string to;
    std::function<void()> undo;
};

enum class Popup
{
    None,
    Difficulty,
    Todo,
    ResetPage,
    DeleteSet,
    Dismiss,
};

struct Entry
{
    std::string label;
    std::string where;
    std::string help;
    std::string words; // Small letters
    int tab;
    int mode;
    const char* page;
    const char* row;
};

struct MenuState
{
    int tab = TabPicture;
    int mode[TabCount] {};
    const char* page[TabCount] {};
    char query[96] {};
    std::string hot; // The row a search result leads to
    double hotUntil = 0.0;
    bool scrollToHot = false;
    bool dirty = false; // OptiScaler's settings wait to be saved
    double changedAt = 0.0;
    double refusedUntil = 0.0;
    std::vector<Waiting> waiting;
    Popup popup = Popup::None;
    bool popupOpen = false;
    int asked = 0;         // The difficulty waiting for a yes
    std::string askedName; // The saved set or crewmate waiting for a yes
    std::string askedId;
    char setName[41] {};
    std::string setNote;
    double askedAt = 0.0; // The last crew order
    bool asking = false;  // One was given since the game started: its answer may be shown
    bool crewSilent = false;
    const char* keyWaiting = nullptr;
    bool customSize = false;
    std::string dragged; // The bar being moved
    float dragLow = 0.0f;
    float dragHigh = 0.0f;
    const Item* help = nullptr; // Pointed at, for the help line
    std::string typing;         // The text box being typed in
    char typed[260] {};
    bool pad = false;
    bool focusFind = false;
    bool scrollTop = false;
};

static Store store;
static MenuState menu;
static Host* host = nullptr; // While drawing

static const Ui::Palette& C() { return Ui::Colors(); }

// SMALL THINGS -----------------------------
static void FindFolder()
{
    static bool looked = false;
    if (looked)
        return;
    looked = true;
    if (store.Find(Util::DllPath().parent_path()) || store.Find(Util::ExePath().parent_path()))
    {
        LOG_INFO("Marauders menu: our mod's folder was found");
        store.Remove("bridge/debug_said"); // From the last time
    }
    else
        LOG_WARN("Marauders menu: our mod's folder was not found, PvE settings can't be changed");
}

// Features:DEBUG_MENU off takes the Debug tab away, from the next start
static bool DebugOn()
{
    static const bool on = !store.Found() || store.On(row_305);
    return on;
}

static const Item* FindItem(const char* id)
{
    for (const auto& page : kPages)
        for (int c = 0; c < page.count; c++)
            for (int i = 0; i < page.cards[c].count; i++)
                if (strcmp(page.cards[c].items[i].id, id) == 0)
                    return &page.cards[c].items[i];
    for (const auto& card : kDebugCards)
        for (int i = 0; i < card.count; i++)
            if (strcmp(card.items[i].id, id) == 0)
                return &card.items[i];
    return nullptr;
}

// The settings of the Basic pages, looked up once. The ids are string literals.
static const Item& ById(const char* id)
{
    static std::vector<std::pair<const char*, const Item*>> known;
    for (const auto& [key, item] : known)
        if (strcmp(key, id) == 0)
            return *item;
    static const Item none { "", 'p', "", "", "", 0, 1, 1, 0, "%.0f", "", "", 0, "" };
    const Item* found = FindItem(id);
    if (found == nullptr)
        return none;
    known.push_back({ found->id, found });
    return *found;
}

// Splits the options of an item in place, in held
static std::vector<const char*> Parts(const char* options, std::string& held)
{
    held = options;
    std::vector<const char*> parts;
    size_t from = 0;
    while (!held.empty())
    {
        parts.push_back(held.c_str() + from);
        const auto at = held.find('|', from);
        if (at == std::string::npos)
            break;
        held[at] = 0;
        from = at + 1;
    }
    return parts;
}

static std::string Number(double value, float step)
{
    const int digits = step >= 1.0f ? 0 : step >= 0.1f ? 1 : step >= 0.01f ? 2 : 3;
    char text[48];
    snprintf(text, sizeof(text), "%.*f", digits, value);
    return text;
}

// A number with its unit, as the design words it
// Named Transparency on screen but kept on disk as how solid: shown, and dragged, the other way round
static bool Transparency(const Item& item)
{
    return strcmp(item.id, "mapsolid") == 0 || strcmp(item.id, "crewsolid") == 0;
}

static std::string Words(const Item& item, double value)
{
    if (std::isnan(value))
        return "Auto";
    if (*item.zero != 0 && std::abs(value - item.zeroAt) < 0.000001)
        return item.zero;
    const std::string unit = item.unit;
    if (Transparency(item))
        value = 100.0 - value;
    if (unit == "m")
        return Number(value / 100.0, value >= 1000.0 ? 1.0f : 0.1f) + " m";
    if (unit == "s")
        return Number(value, item.step) + " s";
    if (unit == "deg")
        return Number(value, item.step) + "\xC2\xB0";
    if (unit == "x")
        return Number(value, item.step) + "x";
    if (unit == "m2")
        return Number(value, 1.0f) + " m2";
    if (unit == "%")
        return Number(value, item.step) + "%";
    if (unit == "pct")
        return Number(std::round(value * 100.0), 1.0f) + "%";
    char text[64];
    snprintf(text, sizeof(text), item.format, value);
    return text;
}

// The upscaler input takes the finished picture, HUD and all, so it needs HUDFix. Every other input brings a picture
// without the HUD, and HUDFix stays off.
static void HudFollowsInput()
{
    auto config = Config::Instance();
    const auto input = config->FGInput.value_or_default();
    if (input == FGInput::NoFG)
        return;
    const bool need = input == FGInput::Upscaler;
    if (config->FGHUDFix.value_or_default() != need)
        config->FGHUDFix = need;
}

static void Changed()
{
    HudFollowsInput();
    menu.dirty = true;
    menu.changedAt = host != nullptr ? host->nowMs : 0.0;
}

// Keeps the list of what waits for the next start. Changing back takes the line out.
static void Wait(const char* name, const std::string& before, const std::string& after, std::function<void()> undo)
{
    for (auto it = menu.waiting.begin(); it != menu.waiting.end(); ++it)
    {
        if (it->name != name)
            continue;
        it->to = after;
        if (it->to == it->from)
            menu.waiting.erase(it);
        return;
    }
    if (before != after)
        menu.waiting.push_back({ name, before, after, std::move(undo) });
}

// LIVE VALUES -----------------------------
static bool FramesOn()
{
    auto config = Config::Instance();
    return config->FGEnabled.value_or_default() && config->FGInput.value_or_default() != FGInput::NoFG &&
           config->FGOutput.value_or_default() != FGOutput::NoFG;
}

static int FrameMaker() { return FramesOn() ? (int) Config::Instance()->FGOutput.value_or_default() : 0; }

// XeFG makes no frames in exclusive full screen, and as the input it leaves the screen black, so the game is held
// borderless while XeFG is at either end
static void HoldBorderless()
{
    static bool held = false;
    auto config = Config::Instance();
    const bool wanted = FramesOn() && (config->FGOutput.value_or_default() == FGOutput::XeFG ||
                                       config->FGInput.value_or_default() == FGInput::XeFG);
    if (wanted && !config->FGXeFGForceBorderless.value_or_default())
    {
        config->FGXeFGForceBorderless = true;
        Changed();
    }
    else if (!wanted && held)
    {
        config->FGXeFGForceBorderless.reset();
        Changed();
    }
    held = wanted;
}

static std::string UpscalerMode() { return store.Upscaler("mode", "off"); }

static bool Upscaling()
{
    const auto mode = UpscalerMode();
    return mode != "off" && mode != "watch";
}

// "Upscaler Input": how our mod hands the frame to OptiScaler, and the mode= that does it (the launcher's table too)
struct Feed
{
    const char* input;
    const char* mode;
};
static constexpr Feed kFeeds[] = { { "dlss", "dlss" }, { "fsr", "fsr31" }, { "xess", "xess" } };
// Our mod's own, in the order of the "Upscaler" list under "Without OptiScaler". fsr3 is FSR 3.1 under both DirectX
static constexpr const char* kDirect[] = { "fsr23", "fsr3", "fsr4", "fsr4lite", "xess" };

// One of our mod's own was picked, or the file names one that is never handed over
static bool WithoutOptiScaler()
{
    if (!Upscaling())
        return false;
    const auto mode = UpscalerMode();
    return store.Upscaler("route", "") == "builtin" || (mode != "dlss" && mode != "fsr31" && mode != "xess");
}

static int FeedIndex()
{
    const bool handed = Upscaling() && !WithoutOptiScaler();
    const auto now = handed ? UpscalerMode() : store.Upscaler("input", "dlss");
    for (int i = 0; i < (int) std::size(kFeeds); i++)
        if (now == (handed ? kFeeds[i].mode : kFeeds[i].input))
            return i;
    return 0;
}

// Upscaling through OptiScaler, fed as "Upscaler Input" says
static void HandOver()
{
    const auto& feed = kFeeds[FeedIndex()];
    store.SetUpscaler({ { "mode", feed.mode }, { "input", feed.input }, { "route", "" } });
}

static void SetFeed(int index)
{
    if (WithoutOptiScaler())
        return;
    if (Upscaling())
        store.SetUpscaler({ { "mode", kFeeds[index].mode }, { "input", kFeeds[index].input }, { "route", "" } });
    else
        store.SetUpscaler({ { "input", kFeeds[index].input } });
}

static int DirectIndex()
{
    const auto mode = UpscalerMode();
    if (mode == "fsr31")
        return 1;
    for (int i = 0; i < (int) std::size(kDirect); i++)
        if (mode == kDirect[i])
            return i;
    return -1;
}

static void SetDirect(int index) { store.SetUpscaler({ { "mode", kDirect[index] }, { "route", "builtin" } }); }

// Without OptiScaler it never sees the upscaler at work, so it has nothing to say about it: our own choice is named
static const char* DirectName()
{
    static const char* names[] = { "Built-in FSR 2.3", "Built-in FSR 3.1", "Built-in FSR 4",
                                   "Built-in FSR 4 small model", "Built-in XeSS" };
    const int index = DirectIndex();
    return index < 0 ? "Our mod's upscaler" : names[index];
}

static void SetBackend(bool without)
{
    if (without && !WithoutOptiScaler())
        SetDirect(1); // FSR 3.1
    else if (!without)
        HandOver();
}

static bool SizeOverridden()
{
    auto config = Config::Instance();
    return config->UpscaleRatioOverrideEnabled.value_or_default() ||
           config->QualityRatioOverrideEnabled.value_or_default();
}

// The Debug page's tools: what each asks of our mod (pve-mod's debug.rs), and how
struct Tool
{
    const char* item;
    const char* action;
    bool closes;     // The game is what you look at next
    int choice = -1; // A list with a button beside it: its place in picked
    bool byName = false; // The mod is told the chosen one's name, else its place in the list
};

static constexpr Tool kTools[] = {
    { "f9-god", "god", false },
    { "f9-bottomless", "bottomless", false },
    { "f9-noclip", "noclip", false },
    { "f9-body", "body", false },
    { "f9-unstuck", "unstuck", false },
    { "f9-outfit", "outfit", false },
    { "f9-givegun", "givegun", false, 0, true },
    { "f9-giveammo", "giveammo", false, 1, true },
    { "f9-gun", "gun", false },
    { "f9-soldier", "soldier", false, 2 },
    { "f9-freeze", "freeze", false },
    { "f9-attack", "attack", false },
    { "f9-extract", "extract", true },
    { "f9-gates", "gates", false },
    { "f9-quickdeploy", "quickdeploy", true },
    { "f9-testraid", "testraid", true },
    { "f9-zthskip", "zthskip", false },
    // A file the mod looks for, not one of its actions
    { "f9-profile", nullptr, false },
};

static int picked[3] {}; // Chosen in the gun, ammo and enemy lists

static const Tool* ToolOf(const Item& item)
{
    if (strncmp(item.id, "f9-", 3) != 0)
        return nullptr;
    for (const auto& tool : kTools)
        if (strcmp(tool.item, item.id) == 0)
            return &tool;
    return nullptr;
}

// Is it code that holds the item, ours or OptiScaler's, not a plain value
static bool IsLive(const Item& item, Live& live)
{
    if (item.row != nullptr)
        return false;
    if (const Tool* tool = ToolOf(item))
    {
        live.usable = store.Found();
        if (strcmp(tool->item, "f9-god") == 0)
            live.value = store.Exists("bridge/god.txt");
        else if (strcmp(tool->item, "f9-profile") == 0)
            live.value = store.Exists("bridge/profile_on");
        else if (tool->choice >= 0)
            live.value = picked[tool->choice];
        else if (strcmp(tool->item, "f9-body") == 0)
            live.value = store.LastLine("config/female_player.txt") == "on";
        return true;
    }
    return host->read && host->read(item.id, live);
}

static void WriteLive(const Item& item, double value)
{
    const Tool* tool = ToolOf(item);
    if (tool == nullptr)
    {
        host->write(item.id, value);
        Changed();
        return;
    }

    if (tool->action == nullptr)
    {
        if (value >= 0.5)
            store.Touch("bridge/profile_on");
        else
            store.Remove("bridge/profile_on");
        return;
    }
    // Picking from a list only remembers it; the button beside it asks
    if (tool->choice >= 0)
    {
        picked[tool->choice] = (int) value;
        return;
    }
    // The body's two halves are one action that switches: the one already chosen does nothing
    Live live;
    if (strcmp(tool->item, "f9-body") == 0 && IsLive(item, live) && live.value == value)
        return;
    if (store.Command(tool->action) && tool->closes)
        host->close();
}

// V-SYNC -----------------------------
// Which route is in effect. D3D games on dxvk/vkd3d-proton have both; on Windows' own D3D only DXGI's.
static bool ThroughVulkan()
{
    const auto& state = State::Instance();
    return state.swapchainApi == Vulkan ||
           (state.dxgiOnVulkan && Config::Instance()->VsyncThroughVulkan.value_or_default());
}

// 0 the game's, 1 off, 2 on
static int Vsync()
{
    auto config = Config::Instance();
    if (ThroughVulkan())
    {
        if (!config->VulkanPresentMode.has_value())
            return 0;
        return config->VulkanPresentMode.value() == 0 ? 1 : 2;
    }
    if (!config->ForceVsync.has_value())
        return 0;
    return config->ForceVsync.value() ? 2 : 1;
}

// A new sync interval on the DXGI present needs XeFG made anew, or XeLL breaks
static void VsyncReset()
{
    auto& state = State::Instance();
    if (state.activeFgOutput == FGOutput::XeFG && state.currentFG != nullptr)
        state.WAR_xefgRequestFGToggle = true;
}

// The Advanced page's V-Sync boxes, on the route in effect
static void TickVsync(int mode)
{
    auto config = Config::Instance();
    if (ThroughVulkan())
    {
        if (mode == 0)
            config->VulkanPresentMode.reset();
        else
            config->VulkanPresentMode = mode == 1 ? 0 : 2; // Immediate or FIFO
    }
    else if (mode == 0)
        config->ForceVsync.reset();
    else
        config->ForceVsync = mode == 2;
    if (mode == 2 && config->VsyncInterval.value_or_default() < 1)
        config->VsyncInterval = 1u;
    Changed();
    VsyncReset();
}

// The number the item holds now
static double Raw(const Item& item)
{
    if (item.row != nullptr)
        return item.row->type == 'o' ? store.Choice(*item.row) : store.Number(*item.row);
    Live live;
    if (IsLive(item, live))
        return live.value;
    if (item.cfg != nullptr)
        return item.cfg->get();
    return item.usual;
}

// Which of the options is chosen
static int Choice(const Item& item)
{
    const std::string id = item.id;
    auto config = Config::Instance();

    if (id == "pve-backend")
        return WithoutOptiScaler() ? 1 : 0;
    if (id == "pve-direct")
        return DirectIndex();
    if (id == "4081")
    {
        switch (host->picked)
        {
        case Pick::Fsr4:
            return 0;
        case Pick::Fsr3:
            return 1;
        case Pick::XeSS:
            return 2;
        case Pick::Fsr2:
            return 3;
        case Pick::DLSS:
            return 4;
        default:
            return -1;
        }
    }
    if (id == "10121")
    {
        const int interval = (int) config->VsyncInterval.value_or_default();
        const int vsync = Vsync();
        return vsync == 1 ? 0 : std::clamp(vsync == 2 ? std::max(interval, 1) : interval, 0, 3);
    }
    if (id == "4272")
        return config->FfxUpscalerIndex.value_or_default();
    if (id == "4310")
    {
        if (config->FsrNonLinearPQ.value_or_default())
            return 3;
        if (config->FsrNonLinearSRGB.value_or_default())
            return 2;
        return config->FsrNonLinearColorSpace.value_or_default() ? 1 : 0;
    }
    if (id == "8141")
    {
        if (!config->RcasEnabled.value_or_default())
            return 0;
        return 1 + (int) config->SharpnessShader.value_or_default();
    }
    if (id == "5908" || id == "6685")
        return FramesOn() ? 1 : 0;
    if (id == "6203")
        return !FramesOn() ? 0 : std::clamp(config->FGXeFGInterpolationCount.value_or_default(), 1, 3);
    if (id == "6397")
        return !FramesOn() ? 0 : std::clamp(config->FGDLSSGInterpolationCount.value_or_default(), 1, 3);
    if (id == "6466")
        return !FramesOn() ? 0 : std::clamp(config->FGFlipMeterInterpolationCount.value_or_default(), 1, 3);

    if (item.row != nullptr)
        return store.Choice(*item.row);

    Live live;
    if (IsLive(item, live))
        return std::isnan(live.value) ? -1 : (int) live.value;

    if (item.cfg != nullptr)
    {
        const double value = item.cfg->get();
        if (item.values == nullptr)
            return std::isnan(value) ? 0 : (int) value;
        std::string held;
        const int count = (int) Parts(item.options, held).size();
        for (int i = 0; i < count; i++)
        {
            if (std::isnan(item.values[i]) ? std::isnan(value) : std::abs(item.values[i] - value) < 0.5)
                return i;
        }
        return -1;
    }
    return (int) item.usual;
}

static bool On(const Item& item) { return Raw(item) >= 0.5; }
static bool On(const char* id) { return On(ById(id)); }

// Is the setting one the menu can change at all
static bool Built(const Item& item)
{
    static const char* specials[] = { "pve-backend", "pve-direct", "4081", "4272", "4310", "8141", "5908",
                                      "6685",        "6203",       "6397", "6466", "7658", "7667" };
    if (item.row != nullptr)
        return true;
    for (const auto id : specials)
        if (strcmp(item.id, id) == 0)
            return true;
    Live live;
    return item.cfg != nullptr || IsLive(item, live);
}

// Why an item does nothing now. dead: it is dimmed.
struct Why
{
    const char* fixed = nullptr;
    char own[160] {};
    bool dead = false;
    const char* text() const { return own[0] != 0 ? own : fixed; }
};

static int Method()
{
    auto config = Config::Instance();
    return config->RcasEnabled.value_or_default() ? 1 + (int) config->SharpnessShader.value_or_default() : 0;
}

// Is what a setting needs there
static bool Met(const std::string& name)
{
    auto config = Config::Instance();
    const bool fsr4 = host->picked == Pick::Fsr4;
    const bool fsr3 = host->picked == Pick::Fsr3;
    const auto out = config->FGOutput.value_or_default();

    if (name == "fsr")
        return fsr3 || fsr4;
    if (name == "fsr4")
        return fsr4;
    if (name == "fsr3")
        return fsr3;
    if (name == "xessi")
        return host->intel && host->picked == Pick::XeSS;
    if (name == "dlss" || name == "nvidia")
        return host->picked == Pick::DLSS;
    if (name == "sharpon")
        return config->OverrideSharpness.value_or_default();
    if (name == "method")
        return Method() > 0;
    if (name == "mas")
        return Method() > 0 && On("8181");
    if (name == "rcas")
        return Method() == 1;
    if (name == "contrast")
        return Method() == 1 && On("8438");
    if (name == "da")
        return Method() == 2 || Method() == 3;
    if (name == "baba")
        return Method() == 4;
    if (name == "opti")
        return Method() == 5;
    if (name == "ratioall")
        return config->UpscaleRatioOverrideEnabled.value_or_default();
    if (name == "ratioq")
        return config->QualityRatioOverrideEnabled.value_or_default();
    if (name == "mip")
        return config->MipmapBiasOverride.has_value();
    if (name == "vkpresent")
        return State::Instance().dxgiOnVulkan || State::Instance().swapchainApi == Vulkan;
    if (name == "lfx1")
        return (int) config->LowLatencyOutput.value_or_default() == 2;
    if (name == "fg" || name == "optifg")
        return FramesOn();
    if (name == "fsrfg")
        return FramesOn() && out == FGOutput::FSRFG;
    if (name == "dlssgout")
        return FramesOn() && out == FGOutput::DLSSG;
    if (name == "xefg")
        return FramesOn() && out == FGOutput::XeFG;
    if (name == "poscustom")
        return Choice(ById("9395")) == 6;
    if (name == "typecustom")
        return Choice(ById("9424")) == 7;
    if (name == "shadow")
        return Choice(ById("9795")) > 0;
    if (name == "customtab")
        return On("11081");
    if (name == "dx11")
        return !host->dx12;
    if (name == "dx12" || name == "dx12own")
        return host->dx12;
    if (name == "otherinput")
        return false;
    if (name == "hull")
        return Choice(ById("maplook")) == 0;
    return true;
}

static const char* MissingText(const std::string& name)
{
    static constexpr std::pair<const char*, const char*> texts[] = {
        { "fsr", "Needs FSR" },
        { "fsr4", "Needs FSR 4" },
        { "fsr3", "Needs FSR 3.1" },
        { "xessi", "Needs XeSS on an Intel card" },
        { "dlss", "Needs DLSS, on an NVIDIA RTX card" },
        { "nvidia", "Needs DLSS, on an NVIDIA RTX card" },
        { "sharpon", "Needs Override" },
        { "method", "Needs a Method other than the upscaler's own" },
        { "mas", "Needs Motion Adaptive Sharpness" },
        { "rcas", "Needs Method: RCAS" },
        { "contrast", "Needs Contrast Enabled" },
        { "da", "Needs Method: Depth Aware" },
        { "baba", "Needs Method: Neural (BaBa)" },
        { "opti", "Needs Method: OptiSharpen" },
        { "ratioall", "Needs Override all" },
        { "ratioq", "Needs Override per quality preset" },
        { "mip", "Needs a bias set" },
        { "vkpresent", "Only where frames go through Vulkan, as under Linux" },
        { "lfx1", "Needs Output: LatencyFleX 1" },
        { "fg", "Needs frame generation on" },
        { "optifg", "Needs frame generation on" },
        { "fsrfg", "Needs FSR FG as FG Output" },
        { "dlssgout", "Needs DLSSG as FG Output" },
        { "xefg", "Needs XeFG as FG Output" },
        { "poscustom", "Needs Overlay Position: Custom" },
        { "typecustom", "Needs Overlay Type: Custom" },
        { "shadow", "Needs Text Shadow" },
        { "customtab", "Needs Show Favourites" },
        { "dx11", "Only under DirectX 11" },
        { "dx12", "Only under DirectX 12" },
        { "dx12own", "Only under DirectX 12" },
        { "otherinput", "No effect: our mod talks to OptiScaler as DLSS" },
        { "hull", "Needs Theme: Hull plate" },
    };
    for (const auto& [key, text] : texts)
        if (name == key)
            return text;
    return "";
}

static Why WhyOf(const char* cond)
{
    Why why;
    if (cond == nullptr || cond[0] == 0 || cond[1] != ':')
        return why;
    const std::string name = cond + 2;
    if (cond[0] == 'x')
    {
        snprintf(why.own, sizeof(why.own), "No effect here: %s", name.c_str());
        why.dead = true;
    }
    else if (cond[0] == 'w')
    {
        if (name.find("Not tried") == std::string::npos && !name.empty())
        {
            snprintf(why.own, sizeof(why.own), "%c%s", (char) std::toupper((unsigned char) name[0]), name.c_str() + 1);
        }
    }
    else if (!Met(name))
    {
        const bool maker = name == "fg" || name == "fsrfg" || name == "dlssgout" || name == "xefg" || name == "optifg";
        why.fixed = maker && !host->dx12 ? "Only under DirectX 12" : MissingText(name);
        why.dead = true;
    }
    return why;
}

// Where two settings meet: which one wins, and whether this one does nothing now
static const char* Meeting(const Item& item, bool& dead)
{
    const std::string id = item.id;
    auto config = Config::Instance();
    if (id == "8107")
    {
        if (Raw(ById("Features:SHARPEN")) > 0.0 && config->OverrideSharpness.value_or_default() &&
            config->Sharpness.value_or_default() > 0.0f)
            return "Adds to the game's Sharpen, below. Use one";
    }
    if (id == "4081" && WithoutOptiScaler())
    {
        dead = true;
        return "Not used without OptiScaler";
    }
    if (id == "scale" && SizeOverridden() && !WithoutOptiScaler())
    {
        dead = true;
        return "Override all, above, wins";
    }
    if (id == "preset" && SizeOverridden() && !WithoutOptiScaler())
    {
        dead = true;
        return "Override all wins";
    }
    if (id == "Features:RENDER_SCALE" && Upscaling())
    {
        dead = true;
        return "No effect while an upscaler is on";
    }
    if (id == "Features:TAAU" && Upscaling())
    {
        dead = true;
        return "Held on while an upscaler is on";
    }
    if (id == "6301" && FrameMaker() == (int) FGOutput::XeFG)
    {
        dead = true;
        return "Held on while XeFG makes the frames";
    }
    return nullptr;
}

// CHANGING -----------------------------
static std::string ValueText(const Item& item)
{
    switch (item.type)
    {
    case 'c':
    case 'r':
    case 'R':
        return On(item) ? "On" : "Off";
    case 'o':
    case 'm':
    {
        std::string held;
        const auto parts = Parts(item.options, held);
        const int chosen = Choice(item);
        return chosen >= 0 && chosen < (int) parts.size() ? parts[chosen] : "";
    }
    case 'g':
        return item.row != nullptr && item.row2 != nullptr
                   ? Words(item, store.Number(*item.row)) + " to " + Words(item, store.Number(*item.row2))
                   : std::string();
    case 'k':
        return item.cfg != nullptr ? host->keyName((int) item.cfg->get()) : std::string();
    default:
        return Words(item, Raw(item));
    }
}

// What is needed to tell, and to undo, a change that waits for the next start
struct Change
{
    std::string before;
    std::function<void()> undo;
};

static Change Before(const Item& item)
{
    Change change;
    // Our own files count at once or say so on the page; only OptiScaler's settings are kept for the foot
    if (item.when != 's' || item.cfg == nullptr)
        return change;
    change.before = ValueText(item);
    const Cfg* cfg = item.cfg;
    const bool had = cfg->has();
    const double old = had ? cfg->get() : 0.0;
    change.undo = [cfg, had, old]
    {
        if (had)
            cfg->set(old);
        else
            cfg->reset();
        Changed();
    };
    return change;
}

static void After(const Item& item, Change& change)
{
    if (item.when == 's' && item.cfg != nullptr)
        Wait(item.label, change.before, ValueText(item), std::move(change.undo));
    if (item.cfg != nullptr)
        Changed();
    if (item.reinit)
        host->reinit();
}

static void SetNumber(const Item& item, double value)
{
    Live live;
    if (IsLive(item, live))
    {
        WriteLive(item, value);
        return;
    }

    auto change = Before(item);
    if (item.row != nullptr)
        store.SetNumber(*item.row, (float) value);
    else if (item.cfg != nullptr)
    {
        if (std::isnan(value))
            item.cfg->reset();
        else
            item.cfg->set(value);
    }
    After(item, change);
}

// The FG Input chosen, kept beside the game while frame generation is off and FGInput says none. The launcher reads and
// writes the same note.
static const std::pair<FGInput, const char*> kInputNames[] = { { FGInput::Upscaler, "upscaler" },
                                                               { FGInput::DLSSG, "dlssg" },
                                                               { FGInput::FSRFG, "fsrfg" },
                                                               { FGInput::XeFG, "xefg" } };

static std::filesystem::path InputNote() { return Util::ExePath().parent_path() / "frame_input.txt"; }

static void KeepInput(FGInput input)
{
    for (const auto& known : kInputNames)
        if (known.first == input)
            std::ofstream(InputNote(), std::ios::trunc) << known.second;
}

// The one in use or last chosen; DLSSG and XeFG cannot be the input and make the frames too.
static FGInput InputFor(FGOutput output)
{
    auto input = Config::Instance()->FGInput.value_or_default();
    if (input == FGInput::NoFG)
    {
        std::string name;
        std::ifstream(InputNote()) >> name;
        for (const auto& known : kInputNames)
            if (name == known.second)
                input = known.first;
    }
    if (input == FGInput::NoFG || (input == FGInput::XeFG && output == FGOutput::XeFG) ||
        (input == FGInput::DLSSG && output == FGOutput::DLSSG))
        return FGInput::FSRFG; // our mod's calls come after either upscaler; "Upscaler" only hears OptiScaler's
    return input;
}

static void SetFrames(FGOutput output)
{
    auto config = Config::Instance();
    if (output == FGOutput::NoFG)
    {
        KeepInput(config->FGInput.value_or_default());
        config->FGInput = FGInput::NoFG;
        config->FGEnabled = false;
    }
    else
    {
        config->FGInput = InputFor(output);
        config->FGOutput = output;
        config->FGEnabled = true;
        // NVIDIA's own runs on its cards only; elsewhere the replacement OptiScaler comes with makes the frames
        if (output == FGOutput::DLSSG)
            config->FGNvngxReplacement = host->rtx ? FGNvngxReplacement::None : FGNvngxReplacement::Nukems;
    }
    HoldBorderless();
    Changed();
}

static void SetCount(CustomOptional<int>& count, int index)
{
    auto config = Config::Instance();
    config->FGEnabled = index > 0;
    if (index > 0)
        count = index;
    host->fgChanged();
    Changed();
}

static void SetChoice(const Item& item, int index)
{
    const std::string id = item.id;
    auto config = Config::Instance();

    if (id == "pve-backend")
    {
        SetBackend(index == 1);
        return;
    }
    if (id == "pve-direct")
    {
        SetDirect(index);
        return;
    }

    if (id == "4081")
    {
        static const Pick picks[] = { Pick::Fsr4, Pick::Fsr3, Pick::XeSS, Pick::Fsr2, Pick::DLSS };
        if (index >= 0 && index < 5 && host->pick(picks[index]))
            Changed();
        return;
    }

    // Sync Int. turns on the V-Sync it belongs to: 0 is Off, more is On
    if (id == "10121")
    {
        if (index > 0)
            config->VsyncInterval = (UINT) index;
        TickVsync(index > 0 ? 2 : 1);
        return;
    }
    if (id == "10023" || id == "10192")
    {
        // A present mode only counts on the Vulkan route, picking one takes it
        if (id == "10192" && index > 0 && State::Instance().dxgiOnVulkan)
            config->VsyncThroughVulkan = true;
        VsyncReset();
    }

    Live live;
    if (IsLive(item, live))
    {
        WriteLive(item, index);
        return;
    }

    auto change = Before(item);
    if (id == "4272")
    {
        config->FfxUpscalerIndex = index;
        Changed();
    }
    else if (id == "4310")
    {
        config->FsrNonLinearSRGB = index == 2;
        config->FsrNonLinearPQ = index == 3;
        config->FsrNonLinearColorSpace = index > 0;
        Changed();
    }
    else if (id == "8141")
    {
        config->RcasEnabled = index > 0;
        if (index > 0)
            config->SharpnessShader = (SharpenShader) (index - 1);
        Changed();
    }
    else if (id == "5908" || id == "6685")
    {
        config->FGEnabled = index > 0;
        host->fgChanged();
        Changed();
    }
    else if (id == "6203")
        SetCount(config->FGXeFGInterpolationCount, index);
    else if (id == "6397")
        SetCount(config->FGDLSSGInterpolationCount, index);
    else if (id == "6466")
        SetCount(config->FGFlipMeterInterpolationCount, index);
    else if (item.row != nullptr)
        store.SetChoice(*item.row, index);
    else if (item.cfg != nullptr)
    {
        const double value = item.values != nullptr ? item.values[index] : (double) index;
        if (std::isnan(value))
            item.cfg->reset();
        else
            item.cfg->set(value);
    }
    After(item, change);
}

static void ResetItem(const Item& item)
{
    if (strcmp(item.id, "pve-backend") == 0)
        SetBackend(false);
    if (item.row != nullptr)
    {
        if (item.type == 'b' || item.type == 't')
            return;
        store.Reset(*item.row);
        if (item.row2 != nullptr)
            store.Reset(*item.row2);
    }
    else if (item.cfg != nullptr)
    {
        if (item.type == 'I')
        {
            for (int i = 0; i < 3; i++)
                if (item.cfg[i].reset != nullptr)
                    item.cfg[i].reset();
            Changed();
            return;
        }
        if (!item.cfg->has())
            return;
        auto change = Before(item);
        item.cfg->reset();
        After(item, change);
    }
}

static bool OwnChange(const Item& item)
{
    return item.row != nullptr && (store.Changed(*item.row) || (item.row2 != nullptr && store.Changed(*item.row2)));
}

// DIFFICULTY -----------------------------
struct Level
{
    int closest = 1; // The difficulty the settings are nearest to
    int own = 0;     // How many differ from it
};

static Level CurrentLevel()
{
    static Level level;
    static unsigned version = 0;
    if (version == store.Version())
        return level;
    version = store.Version();

    int best = std::numeric_limits<int>::max();
    for (int d = 0; d < (int) std::size(kDifficulties); d++)
    {
        int differs = 0;
        for (const auto& page : kPages)
        {
            for (int c = 0; c < page.count; c++)
            {
                for (int i = 0; i < page.cards[c].count; i++)
                {
                    for (const Row* row : { page.cards[c].items[i].row, page.cards[c].items[i].row2 })
                    {
                        // The switches under Features stay whatever the difficulty
                        if (row == nullptr || row->keep != Keep::Tuning || strncmp(row->key, "Features:", 9) == 0)
                            continue;
                        float wanted = row->usual;
                        for (auto value = kDifficulties[d].values; value->id != nullptr; value++)
                        {
                            if (strcmp(value->id, row->key) == 0)
                                wanted = value->value;
                        }
                        differs += std::abs(store.Number(*row) - wanted) > 0.0005f ? 1 : 0;
                    }
                }
            }
        }
        // Normal when nothing tells them apart
        if (differs < best || (differs == best && d == 1))
        {
            best = differs;
            level = { d, differs };
        }
    }
    return level;
}

// DRAWING PIECES -----------------------------
struct Canvas
{
    ImDrawList* draw;
    float x; // Left edge of what is drawn now
    float y; // The next free line
    float w;
};

static Canvas Begin(float padX, float padY)
{
    Canvas canvas;
    canvas.draw = ImGui::GetWindowDrawList();
    const auto at = ImGui::GetCursorScreenPos();
    canvas.x = at.x + u(padX);
    canvas.y = at.y + u(padY);
    canvas.w = ImGui::GetContentRegionAvail().x - u(padX) * 2.0f;
    return canvas;
}

// Tells the scrolling child how tall what was drawn is
static void End(const Canvas& canvas, float padY)
{
    ImGui::SetCursorScreenPos({ canvas.x, canvas.y + u(padY) });
    ImGui::Dummy({ 1.0f, 1.0f });
}

static void Line(ImDrawList* draw, float x, float y, float w, ImU32 color)
{
    draw->AddRectFilled({ x, y }, { x + w, y + std::max(1.0f, std::floor(Ui::Scale())) }, color);
}

static float Paragraph(Canvas& canvas, const char* text, ImU32 color, float size, Weight weight = Weight::Regular)
{
    const auto taken = Ui::Text(canvas.draw, { canvas.x, canvas.y }, color, text, size, weight, canvas.w);
    canvas.y += taken.y;
    return taken.y;
}

// Lights the row a search led to, and scrolls to it
static void Hot(const Canvas& canvas, const char* id, float top, float height)
{
    if (menu.hot != id || host->nowMs > menu.hotUntil)
        return;
    const ImVec2 from { canvas.x - u(6), top };
    const ImVec2 size { canvas.w + u(12), height };
    Ui::Box(canvas.draw, from, size, Ui::Fade(C().flare, 0.16f), C().flare);
    if (menu.scrollToHot)
    {
        ImGui::SetScrollFromPosY(top + height * 0.5f - ImGui::GetWindowPos().y, 0.4f);
        menu.scrollToHot = false;
    }
}

// The under button that sets one of our settings back
static bool BackButton(const char* id, float x, float y)
{
    const float width = Ui::Measure("Back", 13).x + u(16);
    ImGui::PushID(id);
    const auto hit = Ui::Area("back", { x, y }, { width, u(20) });
    ImGui::PopID();
    auto draw = ImGui::GetWindowDrawList();
    Ui::Box(draw, { x, y }, { width, u(20) }, C().back, hit.hovered || hit.focused ? C().flare : C().line);
    Ui::TextCentred(draw, { x, y }, { x + width, y + u(20) }, C().flare, "Back", 13);
    return hit.pressed;
}

// BASIC ROWS -----------------------------
struct RowSpec
{
    const char* id = "";
    const char* name = "";
    const char* under = "";
    const char* why = nullptr;  // Orange, in place of the under words
    const char* good = nullptr; // Green, in place of the under words
    const char* tag = nullptr;
    const Item* back = nullptr; // Gets a Back button while changed
    bool dis = false;
};

struct Placed
{
    ImVec2 at;
    float width;
};

// Text on the left, control on the right. Returns where the control goes.
static Placed Row_(Canvas& canvas, const RowSpec& spec, float controlHeight, float extra = 0.0f)
{
    const float control = u(620);
    const float textWidth = canvas.w - control - u(20);
    const char* under = spec.why != nullptr ? spec.why : spec.good != nullptr ? spec.good : spec.under;

    const float nameHeight = Ui::Measure(spec.name, 19).y;
    const float smallHeight = *under != 0 ? Ui::Measure(under, 16, Weight::Regular, textWidth).y : 0.0f;
    const float height = std::max({ u(70), nameHeight + smallHeight + u(20), controlHeight + extra + u(20) });
    const float top = canvas.y;

    Line(canvas.draw, canvas.x, top, canvas.w, C().line);
    Hot(canvas, spec.id, top, height);

    const float y = top + std::floor((height - nameHeight - smallHeight) * 0.5f);
    const auto name = Ui::Text(canvas.draw, { canvas.x, y }, spec.dis ? C().off : C().bone, spec.name, 19,
                               Weight::Regular, textWidth);
    float x = canvas.x + name.x + u(8);
    const float badge = y + std::floor((nameHeight - u(20)) * 0.5f);
    if (spec.tag != nullptr)
        x += Ui::Tag(canvas.draw, { x, badge }, spec.tag) + u(8);
    if (spec.back != nullptr && OwnChange(*spec.back) && BackButton(spec.id, x, badge))
        ResetItem(*spec.back);
    Ui::Text(canvas.draw, { canvas.x, y + nameHeight },
             spec.why != nullptr    ? C().flare
             : spec.good != nullptr ? C().patina
             : spec.dis             ? C().off
                                    : C().dim,
             under, 16, Weight::Regular, textWidth);

    canvas.y += height;
    return { { canvas.x + canvas.w - control, top + std::floor((height - controlHeight - extra) * 0.5f) }, control };
}

static int Choices(const Placed& at, const char* id, std::initializer_list<const char*> labels, int chosen,
                   unsigned off = 0, bool allOff = false)
{
    return Ui::Segments(id, at.at, at.width, u(42), labels.begin(), (int) labels.size(), chosen, off, 18, allOff);
}

// A bar with its value beside it. True once let go after a change; value holds what to write.
static bool BarWithValue(const char* id, ImVec2 at, float width, float& value, float least, float most, float step,
                         bool dis, const std::function<std::string(float)>& words, float valueWidth = 110.0f,
                         float size = 19)
{
    const bool dragged = menu.dragged == id;
    float shown = dragged ? menu.dragLow : value;
    bool letGo = false;
    const float bar = width - u(valueWidth) - u(8);
    const bool moving = Ui::Bar(id, at, { bar, u(28) }, shown, least, most, step, dis, letGo);
    if (moving)
    {
        menu.dragged = id;
        menu.dragLow = shown;
    }
    const auto text = words(shown);
    Ui::TextRight(ImGui::GetWindowDrawList(), { at.x + bar, at.y }, { at.x + width, at.y + u(28) },
                  dis ? C().off : C().bone, text.c_str(), size);
    // Written once it is let go, not on every frame of the pull
    if (letGo || (dragged && !moving))
    {
        const bool changed = std::abs(shown - value) > 0.00001f;
        menu.dragged.clear();
        value = shown;
        return changed;
    }
    return false;
}

// An item's slider; a Transparency one runs from solid on the left
static bool ItemBar(const Item& item, const char* id, ImVec2 at, float width, float& value, bool dis,
                    const std::function<std::string(float)>& words, float valueWidth = 110.0f, float size = 19)
{
    const float ends = item.least + item.most;
    const bool turned = Transparency(item);
    float place = turned ? ends - value : value;
    const std::function<std::string(float)> usual = [&](float v) { return Words(item, turned ? ends - v : v); };
    if (!BarWithValue(id, at, width, place, item.least, item.most, item.step, dis, words ? words : usual, valueWidth,
                      size))
        return false;
    value = turned ? ends - place : place;
    return true;
}

static void SliderRow(Canvas& canvas, const char* id, const char* name, const char* under,
                      const std::function<std::string(float)>& words, const char* tag = nullptr, bool dis = false,
                      const char* why = nullptr)
{
    const Item& item = ById(id);
    ImGui::PushID(id);
    const auto at = Row_(canvas, { id, name, under, why, nullptr, tag, &item, dis }, u(28));
    float value = (float) Raw(item);
    const bool off = dis || (item.row != nullptr && !store.Found());
    if (ItemBar(item, id, at.at, at.width, value, off, words))
        SetNumber(item, value);
    ImGui::PopID();
}

static void SwitchRow(Canvas& canvas, const char* id, const char* name, const char* under, const char* tag = nullptr,
                      bool dis = false, const char* why = nullptr)
{
    const Item& item = ById(id);
    ImGui::PushID(id);
    const auto at = Row_(canvas, { id, name, under, why, nullptr, tag, &item, dis }, u(42));
    const bool on = On(item);
    if (Ui::Switch("sw", at.at, on, dis || (item.row != nullptr && !store.Found())))
        SetNumber(item, on ? 0.0 : 1.0);
    ImGui::PopID();
}

static void StepRow(Canvas& canvas, const char* id, const char* name, const char* under, const char* tag)
{
    const Item& item = ById(id);
    ImGui::PushID(id);
    const auto at = Row_(canvas, { id, name, under, nullptr, nullptr, tag, &item, false }, u(42));
    std::string held;
    const auto parts = Parts(item.options, held);
    const int count = (int) parts.size();
    const int chosen = std::clamp(Choice(item), 0, std::max(count - 1, 0));
    const int step = Ui::Stepper("step", at.at, { at.width, u(42) }, count > 0 ? parts[chosen] : "", !store.Found());
    if (step != 0 && count > 0)
        SetChoice(item, (chosen + step + count) % count);
    ImGui::PopID();
}

// PICTURE -----------------------------
struct Quality
{
    const char* name;
    const char* value;
    float ratio;
};
static constexpr Quality kQualities[] = { { "Native AA", "native", 1.0f },
                                          { "Quality", "quality", 1.5f },
                                          { "Balanced", "balanced", 1.7f },
                                          { "Performance", "performance", 2.0f } };

// The pixels the game draws along one side. Our mod asks it in whole percent and it rounds up (its main menu takes a
// further hundredth off, which the strip below shows)
static int Drawn(float full, float ratio)
{
    const int percent = std::clamp((int) std::lround(100.0f / ratio), 50, 100);
    return ((int) full * percent + 99) / 100;
}

static void PickQuality(int index)
{
    auto config = Config::Instance();
    menu.customSize = false;
    std::vector<std::pair<std::string, std::string>> values { { "preset", kQualities[index].value }, { "scale", "" } };
    if (!Upscaling())
        HandOver();
    store.SetUpscaler(values);
    // A size fixed in OptiScaler would win over the one just picked
    if (SizeOverridden())
    {
        config->UpscaleRatioOverrideEnabled = false;
        config->QualityRatioOverrideEnabled = false;
        Changed();
        host->reinit();
    }
}

static void PickCustom()
{
    auto config = Config::Instance();
    menu.customSize = true;
    if (config->UpscaleRatioOverrideEnabled.value_or_default())
        return;
    const auto preset = store.Upscaler("preset", "quality");
    float ratio = 1.5f;
    for (const auto& quality : kQualities)
        ratio = preset == quality.value ? quality.ratio : ratio;
    config->UpscaleRatioOverrideValue = ratio;
    config->UpscaleRatioOverrideEnabled = true;
    Changed();
    host->reinit();
}

// 0 the game's, 1 calmer, -1 something of one's own
static int Edges()
{
    auto config = Config::Instance();
    if (!config->MipmapBiasOverride.has_value() && !config->AnisotropyOverride.has_value())
        return 0;
    return std::abs(config->MipmapBiasOverride.value_or(0.0f) - 0.5f) < 0.001f &&
                   config->AnisotropyOverride.value_or(0) == 16
               ? 1
               : -1;
}

static void SetEdges(int index)
{
    const int before = Edges();
    if (before == index)
        return;
    host->setEdges(index == 1);
    Changed();
    Wait("Texture filtering", before == 1 ? "Calmer" : "Default", index == 1 ? "Calmer" : "Default",
         [before]
         {
             host->setEdges(before == 1);
             Changed();
         });
}

static void PickUpscaler(int index)
{
    static const Pick picks[] = { Pick::Fsr4, Pick::Fsr3, Pick::XeSS, Pick::DLSS };
    if (index == 0)
    {
        store.SetUpscaler({ { "mode", "off" } });
        return;
    }
    if (host->pick(picks[index - 1]))
    {
        HandOver(); // Our mod hands the picture to OptiScaler
        Changed();
        menu.refusedUntil = 0.0;
    }
    else
        menu.refusedUntil = host->nowMs + 5000.0;
}

static void DrawPicture(Canvas& canvas)
{
    auto config = Config::Instance();
    const auto display = ImGui::GetIO().DisplaySize;
    const bool found = store.Found();
    const bool off = !Upscaling();

    if (!found)
    {
        canvas.y += u(8);
        Paragraph(canvas, "Our mod was not found, so Quality can't be changed. Start the game from the launcher.",
                  C().flare, 18);
    }

    // Which of the two upscaling systems runs comes first: what follows shows that one's choices only
    {
        RowSpec spec { "with", "Upscale with",
                       WithoutOptiScaler() ? "The upscalers built into this mod"
                                           : "OptiScaler's upscalers. Built-in uses the ones that come with this mod" };
        spec.dis = !found;
        const auto at = Row_(canvas, spec, u(42));
        const int now = off ? -1 : WithoutOptiScaler() ? 1 : 0;
        if (const int with = Choices(at, "with", { "OptiScaler", "Built-in" }, now, 0, !found); with >= 0)
        {
            SetBackend(with == 1);
            Changed();
        }
    }

    // Quality, the whole width
    const float top = canvas.y;
    canvas.y += u(10);
    Paragraph(canvas, "Quality", found ? C().bone : C().off, 19);
    char text[160];
    if (off)
        snprintf(text, sizeof(text), "Pick a step to turn upscaling on. Now the game draws at full size by itself");
    else
        snprintf(text, sizeof(text),
                 "How large the game draws before the picture is enlarged to %.0fx%.0f. Smaller is faster", display.x,
                 display.y);
    Paragraph(canvas, text, C().dim, 16);
    canvas.y += u(10);

    const bool direct = WithoutOptiScaler(); // OptiScaler's own sizes and sharpening do not reach our upscalers
    const auto preset = store.Upscaler("preset", "quality");
    const bool custom = (!direct && (menu.customSize || SizeOverridden())) || !store.Upscaler("scale", "").empty();
    char sizes[5][32] {};
    const char* names[5] {};
    const char* subs[5] {};
    int chosen = custom ? 4 : -1;
    for (int i = 0; i < 4; i++)
    {
        names[i] = kQualities[i].name;
        snprintf(sizes[i], sizeof(sizes[i]), "%dx%d", Drawn(display.x, kQualities[i].ratio),
                 Drawn(display.y, kQualities[i].ratio));
        subs[i] = sizes[i];
        if (!custom && !off && preset == kQualities[i].value)
            chosen = i;
    }
    names[4] = "Custom";
    float ratio = config->UpscaleRatioOverrideValue.value_or_default();
    if (config->UpscaleRatioOverrideEnabled.value_or_default())
        snprintf(sizes[4], sizeof(sizes[4]), "%dx%d", Drawn(display.x, ratio), Drawn(display.y, ratio));
    else
        snprintf(sizes[4], sizeof(sizes[4]), "Any size");
    subs[4] = sizes[4];
    if (off)
        chosen = -1;

    // A size of one's own is OptiScaler's
    const int pressed =
        Ui::Tiles("quality", { canvas.x, canvas.y }, canvas.w, names, subs, direct ? 4 : 5, chosen, !found);
    canvas.y += u(74);
    if (pressed >= 0 && pressed < 4)
        PickQuality(pressed);
    else if (pressed == 4 && !direct)
    {
        if (off)
            PickQuality(1);
        PickCustom();
    }

    if (config->UpscaleRatioOverrideEnabled.value_or_default() && !off && !direct)
    {
        canvas.y += u(12);
        const float lead = Ui::Measure("Shrink by", 19).x + u(16);
        Ui::Text(canvas.draw, { canvas.x, canvas.y }, C().bone, "Shrink by", 19);
        if (BarWithValue(
                "ratio", { canvas.x + lead, canvas.y }, canvas.w - lead, ratio, 1.0f, 2.0f, 0.05f, false,
                [](float v) { return Number(v, 0.01f) + "x"; }, 80))
        {
            config->UpscaleRatioOverrideValue = ratio;
            Changed();
            host->reinit();
        }
        canvas.y += u(28);
    }
    canvas.y += u(10);
    Hot(canvas, "q", top, canvas.y - top);

    if (direct)
    {
        // DLSS is listed, never to be picked, so nobody wonders where it went
        const auto at = Row_(canvas,
                             { "own", "Upscaler",
                               "Which built-in upscaler enlarges the picture. DLSS is under OptiScaler, for NVIDIA "
                               "cards. DLSSG is not an upscaler: it is frame generation, under Frame rate" },
                             u(42));
        if (const int own = Choices(at, "own", { "Off", "FSR 2.3", "FSR 3.1", "FSR 4", "FSR 4 small", "XeSS", "DLSS" },
                                    DirectIndex() + 1, 1u << 6);
            own >= 0)
        {
            if (own == 0)
                store.SetUpscaler({ { "mode", "off" } });
            else
                SetDirect(own - 1);
            Changed();
        }
    }
    else
    {
        {
            RowSpec spec {
                "up", "Upscaler",
                host->rtx ? "Which of OptiScaler's upscalers enlarges the picture. DLSSG is frame generation, under "
                            "Frame rate"
                          : "Which of OptiScaler's upscalers enlarges the picture. DLSS needs an NVIDIA RTX card. "
                            "DLSSG is frame generation, under Frame rate"
            };
            if (host->nowMs < menu.refusedUntil)
                spec.why = "This PC can't run that one";
            spec.dis = !found;
            const auto at = Row_(canvas, spec, u(42));
            int now = 0;
            if (!off)
                now = host->picked == Pick::Fsr4   ? 1
                      : host->picked == Pick::Fsr3 ? 2
                      : host->picked == Pick::XeSS ? 3
                      : host->picked == Pick::DLSS ? 4
                                                   : -1;
            if (const int up = Choices(at, "up", { "Off", "FSR 4", "FSR 3.1", "XeSS", "DLSS" }, now,
                                       host->rtx ? 0u : 1u << 4, !found);
                up >= 0)
                PickUpscaler(up);
        }

        {
            RowSpec spec { "in", "Upscaler Input",
                           "How our mod sends the picture to OptiScaler. It does not change which upscaler runs" };
            spec.dis = !found;
            const auto at = Row_(canvas, spec, u(42));
            if (const int in = Choices(at, "in", { "DLSS", "FSR", "XeSS" }, FeedIndex(), 0, spec.dis); in >= 0)
                SetFeed(in);
        }

        {
            ImGui::PushID("sharp");
            const bool dis = off;
            RowSpec spec { "sharp", "Sharpness", "0 is none" };
            spec.dis = dis;
            spec.why = off ? "Needs an upscaler" : nullptr;
            const auto at = Row_(canvas, spec, u(28));
            float sharpness =
                config->OverrideSharpness.value_or_default() ? config->Sharpness.value_or_default() : 0.0f;
            if (BarWithValue("sharp", at.at, at.width, sharpness, 0.0f, 1.0f, 0.01f, dis,
                             [](float v) { return Number(std::round(v * 100.0f), 1.0f) + "%"; }))
            {
                config->OverrideSharpness = sharpness > 0.0f;
                config->Sharpness = sharpness;
                Changed();
            }
            ImGui::PopID();
        }
    }

    {
        RowSpec spec { "edges", "Texture filtering",
                       Edges() >= 0 ? "Calmer shimmers less, with slightly softer textures"
                                    : "Custom, set on the Textures page" };
        spec.tag = "Next start";
        const auto at = Row_(canvas, spec, u(42));
        if (const int edges = Choices(at, "edges", { "Default", "Calmer" }, Edges()); edges >= 0)
            SetEdges(edges);
    }

    SliderRow(canvas, "Features:FOV", "Field of view", "How wide you see. Not tried in the game yet", nullptr,
              "Next start");
    SwitchRow(canvas, "Features:MOTION_BLUR", "Motion blur", "Smears the picture as you turn");
    SwitchRow(canvas, "Features:FP_MASK", "First-person mask", "The edge of the mask and goggles you see in raids",
              "Next start");
}

// FRAME RATE -----------------------------
// 0 the game's limit, 1 none, 2 one's own
static int LimitMode()
{
    if (!On("Features:UNLIMITED_FPS"))
        return 0;
    return Config::Instance()->FramerateLimit.value_or_default() > 0.0f ? 2 : 1;
}

static void SetLimit(int mode)
{
    auto config = Config::Instance();
    SetNumber(ById("Features:UNLIMITED_FPS"), mode > 0 ? 1.0 : 0.0);
    if (mode == 2)
    {
        if (config->FramerateLimit.value_or_default() <= 0.0f)
            config->FramerateLimit = 120.0f;
    }
    else
        config->FramerateLimit = 0.0f;
    Changed();
}

static void SetVsync(int mode)
{
    auto config = Config::Instance();
    static const char* names[] = { "Default", "Off", "On" };
    const int before = Vsync();
    if (before == mode)
        return;
    if (ThroughVulkan())
    {
        if (mode == 0)
            config->VulkanPresentMode.reset();
        else
            config->VulkanPresentMode = mode == 1 ? 0 : 2; // Immediate or FIFO
    }
    else if (mode == 0)
    {
        config->ForceVsync.reset();
        config->OverrideVsync.reset();
    }
    else
    {
        config->OverrideVsync = true;
        config->ForceVsync = mode == 2;
    }
    Changed();
    VsyncReset();
    if (!ThroughVulkan())
        Wait("V-Sync", names[before], names[mode], [before] { SetVsync(before); });
}

static const char* kMakers[] = { "Off", "FSR", "XeFG", "DLSS" };
static constexpr FGOutput kOutputs[] = { FGOutput::NoFG, FGOutput::FSRFG, FGOutput::XeFG, FGOutput::DLSSG };

static int MakerIndex()
{
    const int maker = FrameMaker();
    for (int i = 0; i < 4; i++)
        if ((int) kOutputs[i] == maker)
            return i;
    return -1;
}

static void PickMaker(int index)
{
    const int before = MakerIndex();
    if (before == index)
        return;
    SetFrames(kOutputs[index]);
    if (before >= 0)
        Wait("Frame generation", kMakers[before], kMakers[index], [before] { SetFrames(kOutputs[before]); });
}

static void DrawRate(Canvas& canvas)
{
    auto config = Config::Instance();

    {
        const int mode = LimitMode();
        RowSpec spec { "lim", "FPS Limit",
                       mode == 0   ? "Default holds you near 120"
                       : mode == 1 ? "As fast as this PC can"
                                   : "Holds the game here" };
        const float extra = mode == 2 ? u(34) : 0.0f;
        const auto at = Row_(canvas, spec, u(42), extra);
        if (const int pressed = Choices(at, "lim", { "Default", "None", "Custom" }, mode, 0, !store.Found());
            pressed >= 0)
            SetLimit(pressed);
        if (mode == 2)
        {
            float limit = config->FramerateLimit.value_or_default();
            if (BarWithValue("limv", { at.at.x, at.at.y + u(48) }, at.width, limit, 30.0f, 200.0f, 1.0f, false,
                             [](float v) { return Number(v, 1.0f) + " fps"; }))
            {
                config->FramerateLimit = limit;
                Changed();
            }
        }
    }

    {
        const int vsync = Vsync();
        RowSpec spec { "vs", "V-Sync",
                       vsync == 1   ? "Least delay. The picture may tear"
                       : vsync == 2 ? "No tearing, a little more delay"
                                    : "As set in the game's own settings" };
        if (!ThroughVulkan() && vsync != 0)
            spec.tag = "Next start";
        const auto at = Row_(canvas, spec, u(42));
        if (const int pressed = Choices(at, "vs", { "Default", "Off", "On" }, vsync); pressed >= 0)
            SetVsync(pressed);
    }

    {
        const auto at = Row_(canvas, { "lat", "Low latency", "Less delay between your mouse and the screen" }, u(42));
        const bool on = (int) config->FN_ForceReflex.value_or_default() != 1;
        if (Ui::Switch("lat", at.at, on, false))
        {
            config->FN_ForceReflex = (ForceReflex) (on ? 1 : 2);
            Changed();
        }
    }

    const bool noUpscaler = !Upscaling();
    const bool blocked = !host->dx12 || noUpscaler;
    const int maker = MakerIndex();
    {
        RowSpec spec { "fg", "Frame generation",
                       "OptiScaler adds a frame after each drawn one: smoother, a little more mouse delay" };
        spec.tag = "Next start";
        static char working[96];
        if (!host->dx12)
            spec.why = "Needs DirectX 12. Choose it below, then start the game again";
        else if (noUpscaler)
            spec.why = "Needs an upscaler: pick one under Graphics";
        else if (WithoutOptiScaler() && InputFor(config->FGOutput.value_or_default()) == FGInput::Upscaler)
            spec.why = "No frames Without OptiScaler with FG Input Upscaler. Change one of the two";
        else if (FrameMaker() != host->fgRunning)
            spec.why = FrameMaker() != 0 ? "Starts with the next game start" : "Stops with the next game start";
        else if (host->fgRunning != 0)
        {
            int made = 1;
            if (host->fgRunning == (int) FGOutput::XeFG)
                made = std::max(config->FGXeFGInterpolationCount.value_or_default(), 1);
            else if (host->fgRunning == (int) FGOutput::DLSSG)
                made = std::max(config->FGDLSSGInterpolationCount.value_or_default(), 1);
            snprintf(working, sizeof(working), "Working: %.0f drawn, %.0f shown", host->fps, host->fps * (made + 1));
            spec.good = working;
        }

        const char* note = nullptr;
        static std::string whence;
        if (!blocked)
        {
            if (maker == 1)
            {
                const auto input = config->FGInput.value_or_default();
                whence = std::string("OptiScaler makes the frames with FSR, from what ") +
                         (input == FGInput::DLSSG   ? "our mod hands over as DLSSG (FG Input)."
                          : input == FGInput::FSRFG ? "our mod hands over as FSR FG (FG Input)."
                          : input == FGInput::XeFG  ? "our mod hands over as XeFG (FG Input)."
                                                    : "the upscaler draws (FG Input: Upscaler).");
                note = whence.c_str();
            }
            else if (maker == 2)
                note = "XeFG makes no frames in full screen, so the game is held borderless.";
            else if (maker == 3)
                note = host->rtx ? "NVIDIA's own, on your card."
                                 : "On this card OptiScaler stands in for NVIDIA: the frames are made with FSR.";
            else if (host->dlssgFiles)
                note = "Upscaling under Graphics adds no frames; this does. FSR and XeFG run on any card.";
            else
                note = "FSR and XeFG run on any card. DLSS needs NVIDIA's files: get them in the launcher.";
        }
        const float extra = note != nullptr ? Ui::Measure(note, 16, Weight::Regular, u(620)).y + u(5) : 0.0f;
        const auto at = Row_(canvas, spec, u(42), extra);
        // Off stays open while the rest is out of reach
        const unsigned off = blocked ? 0b1110u : host->dlssgFiles ? 0u : 1u << 3;
        if (const int pressed = Choices(at, "fg", { "Off", "FSR", "XeFG", "DLSS" }, blocked ? 0 : maker, off);
            pressed >= 0)
            PickMaker(pressed);
        if (note != nullptr)
            Ui::Text(canvas.draw, { at.at.x, at.at.y + u(47) }, C().dim, note, 16, Weight::Regular, at.width);
    }

    {
        const bool dis = blocked || !FramesOn();
        const bool upscaler = config->FGInput.value_or_default() == FGInput::Upscaler;
        RowSpec spec { "hud", "HUDFix", "Set by itself from the frame generation input" };
        spec.dis = dis;
        spec.why = dis        ? "Needs frame generation"
                   : upscaler ? "On: the Upscaler input needs it"
                              : "Off: this input already leaves out the HUD";
        const auto at = Row_(canvas, spec, u(42));
        Ui::Switch("hud", at.at, config->FGHUDFix.value_or_default() && !dis, true);
    }

    {
        const Item& item = ById("directx");
        const int chosen = Choice(item);
        const int running = host->dx12 ? 1 : 0;
        static char under[48];
        snprintf(under, sizeof(under), "%d is running now", host->dx12 ? 12 : 11);
        RowSpec spec { "dx", "DirectX",
                       chosen != running ? under : "12 is newer in this game and needed for frame generation" };
        spec.tag = "Next start";
        const auto at = Row_(canvas, spec, u(42));
        if (const int pressed = Choices(at, "dx", { "11", "12" }, chosen, 0, !store.Found());
            pressed >= 0 && pressed != chosen)
        {
            SetChoice(item, pressed);
            Wait("DirectX", running == 1 ? "12" : "11", pressed == 1 ? "12" : "11",
                 [running] { SetChoice(ById("directx"), running); });
        }
    }

    {
        static const FpsOverlay types[] = { FpsOverlay_JustFPS, FpsOverlay_Detailed, FpsOverlay_FullGraph };
        const auto key = host->keyName(config->FpsShortcutKey.value_or_default());
        static char under[96];
        snprintf(under, sizeof(under), "%s shows or hides it", key.c_str());
        const auto at = Row_(canvas, { "fps", "FPS Overlay", under }, u(42));
        int shown = config->ShowFps.value_or_default() ? -1 : 0;
        for (int i = 0; i < 3 && shown < 0; i++)
            shown = config->FpsOverlayType.value_or_default() == types[i] ? i + 1 : shown;
        if (const int type = Choices(at, "fps", { "Off", "Just FPS", "Detailed", "Full + Graph" }, shown); type >= 0)
        {
            config->ShowFps = type > 0;
            if (type > 0)
                config->FpsOverlayType = types[type - 1];
            Changed();
        }
    }

    {
        // across the top, then across the bottom: as they sit on the screen
        static const FpsOverlayPos places[] = { FpsOverlayPos_TopLeft,      FpsOverlayPos_TopCenter,
                                                FpsOverlayPos_TopRight,     FpsOverlayPos_BottomLeft,
                                                FpsOverlayPos_BottomCenter, FpsOverlayPos_BottomRight };
        const bool shows = config->ShowFps.value_or_default();
        RowSpec spec { "fpspos", "FPS Overlay Position", "The Mini Map is at the top left" };
        spec.dis = !shows;
        spec.why = shows ? nullptr : "Turn the FPS Overlay on first";
        const auto at = Row_(canvas, spec, u(42));
        int now = -1;
        for (int i = 0; i < 6; i++)
            now = config->FpsOverlayPosition.value_or_default() == places[i] ? i : now;
        if (const int place = Choices(at, "fpspos", { "Top L", "Top C", "Top R", "Bottom L", "Bottom C", "Bottom R" },
                                      now, 0, !shows);
            place >= 0)
        {
            config->FpsOverlayPosition = places[place];
            Changed();
        }
    }
}

// RAID -----------------------------
static const char* kLevelWords[] = { "Slow to react, poor shots", "Default", "Quicker, better shots",
                                     "They rarely miss" };

static void DrawRaid(Canvas& canvas)
{
    const auto level = CurrentLevel();
    const float top = canvas.y;
    canvas.y += u(10);
    Paragraph(canvas, "Difficulty", C().bone, 19);
    char text[96];
    if (level.own > 0)
        snprintf(text, sizeof(text), "%s, with %d custom change%s", kDifficulties[level.closest].name, level.own,
                 level.own == 1 ? "" : "s");
    else
        snprintf(text, sizeof(text), "How well everyone you meet fights");
    Paragraph(canvas, text, C().dim, 16);
    canvas.y += u(10);

    char changed[32];
    if (level.own > 0)
        snprintf(changed, sizeof(changed), "%d changed", level.own);
    else
        snprintf(changed, sizeof(changed), "Change it in Advanced");
    const char* names[5] {};
    const char* subs[5] {};
    for (int i = 0; i < 4; i++)
    {
        names[i] = kDifficulties[i].name;
        subs[i] = kLevelWords[i];
    }
    names[4] = "Custom";
    subs[4] = changed;
    const int pressed = Ui::Tiles("difficulty", { canvas.x, canvas.y }, canvas.w, names, subs, 5,
                                  level.own > 0 ? 4 : level.closest, !store.Found());
    canvas.y += u(84);
    if (pressed == 4)
    {
        menu.mode[TabRaid] = 1;
        menu.page[TabRaid] = "kinds";
    }
    else if (pressed >= 0)
    {
        if (level.own > 0)
        {
            menu.asked = pressed;
            menu.popup = Popup::Difficulty;
        }
        else
            store.ApplyDifficulty(kDifficulties[pressed]);
    }
    Hot(canvas, "dif", top, canvas.y - top);

    StepRow(canvas, "length", "Raid length", "", "Next raid");
    StepRow(canvas, "gate", "Space gate arrives", "When the way out opens", "Next raid");
    StepRow(canvas, "condition", "Raid conditions", "Changes some settings for one raid. Yours come back after it",
            nullptr);
    SliderRow(canvas, "Spawns:CREWS", "Rival crews", "Fewer is calmer, and runs better",
              [](float v) { return v < 0.5f ? std::string("All 11") : Number(v, 1.0f); });
    SliderRow(canvas, "Crews:BARON", "Red Baron", "He hunts every ship he sees",
              [](float v)
              {
                  return v >= 0.999f  ? std::string("Every raid")
                         : v > 0.001f ? Number(std::round(v * 100.0f), 1.0f) + "%"
                                      : std::string("Never");
              });
    SliderRow(canvas, "Loot:FLOOR_LOOT", "Floor loot", "1x is the game as made", nullptr);
    SliderRow(canvas, "Loot:BODY_LOOT", "Loot on bodies", "1x is the game as made", nullptr);
    SwitchRow(canvas, "Features:KEEP_PROGRESS_ON_DEATH", "Keep contract progress when you die",
              "Your gear is still lost. Not tried in the game yet");
}

// MAP AND HUD -----------------------------
static void LookRow(Canvas& canvas, const char* id, const char* under)
{
    const Item& item = ById("maplook");
    const auto at = Row_(canvas, { id, "Theme", under, nullptr, nullptr, nullptr, &item }, u(42));
    if (const int look =
            Choices(at, id, { "Hull plate", "Field chart", "Helm scope" }, Choice(item), 0, !store.Found());
        look >= 0)
        SetChoice(item, look);
}

static void DrawMap(Canvas& canvas)
{
    const bool map = On("Features:MINIMAP");
    const char* why = map ? nullptr : "Needs Minimap and full map";

    SwitchRow(canvas, "Features:MINIMAP", "Minimap and full map", "");
    LookRow(canvas, "maplook", "The maps, the mine board, Crew Health and this menu");
    SliderRow(canvas, "mapsize", "Mini Map size", "", nullptr, nullptr, !map, why);
    SliderRow(canvas, "mapsolid", "Transparency", "Higher is more see-through", nullptr, nullptr, !map, why);
    SwitchRow(canvas, "mapminimal", "Minimal Mini Map", "No frame: only the plan, the way and your tasks as words",
              nullptr, !map, why);
    SwitchRow(canvas, "Features:MAP_TASKS", "Tasks and Location", "The next step of your contracts, on the map",
              nullptr, !map, why);
    SwitchRow(canvas, "Features:CREW_HUD", "Crew Health", "Name, health and heartbeat of each crewmate");
    SwitchRow(canvas, "Features:HINTS", "First-time hints", "A short line the first time you reach something new");
    SwitchRow(canvas, "Features:DEATH_SCREEN", "Death screen", "After a death: who, with what, from how far");
}

// MENU -----------------------------
static void StopWaitingForKey()
{
    if (menu.keyWaiting != nullptr)
    {
        menu.keyWaiting = nullptr;
        host->captureKey(false);
    }
}

// The key, and a button to change it
// What already has a key, the game's own keys first: our mod writes those, as they are bound in the game now
static std::string TakenBy(int key)
{
    std::stringstream in(store.Content("bridge/taken_keys.txt"));
    std::string line;
    while (std::getline(in, line))
    {
        const auto at = line.find(' ');
        if (at != std::string::npos && std::atoi(line.c_str()) == key)
            return line.substr(at + 1);
    }
    return {};
}

// A key that was turned down, said in its place until "Change" is pressed again
static std::map<std::string, std::string> refusedKey;

static void KeyControl(const Item& item, ImVec2 at, float width, float height)
{
    if (item.cfg == nullptr)
        return;
    bool waiting = menu.keyWaiting == item.id;
    if (waiting)
    {
        const int key = host->capturedKey();
        if (key != 0 && key != VK_LBUTTON && key != VK_RBUTTON && key != VK_MBUTTON)
        {
            if (const auto game = TakenBy(key); key != VK_ESCAPE && key != VK_BACK && !game.empty())
                refusedKey[item.id] = host->keyName(key) + " is taken: " + game;
            else if (key != VK_ESCAPE)
                SetNumber(item, key == VK_BACK ? (double) UnboundKey : (double) key);
            StopWaitingForKey();
            waiting = false;
        }
    }
    const float button = std::max(u(70), Ui::Measure("Change", 18).x + u(24));
    const float cap = std::min(u(300), width) - button - u(6);
    auto draw = ImGui::GetWindowDrawList();
    Ui::Box(draw, at, { cap, height }, 0, waiting ? C().flare : C().dim);
    const auto refused = refusedKey.find(item.id);
    const auto name = waiting                       ? std::string("Press a key")
                      : refused != refusedKey.end() ? refused->second
                                                    : host->keyName((int) item.cfg->get());
    Ui::TextCentred(draw, at, { at.x + cap, at.y + height }, waiting ? C().flare : C().bone, name.c_str(), 18,
                    Weight::SemiBold);
    ImGui::PushID(item.id);
    if (Ui::Button("key", { at.x + cap + u(6), at.y }, { button, height }, waiting ? "Cancel" : "Change", 18))
    {
        StopWaitingForKey();
        refusedKey.erase(item.id);
        if (!waiting)
        {
            menu.keyWaiting = item.id;
            host->captureKey(true);
        }
    }
    ImGui::PopID();
}

// The map's keys, which our mod reads. Its own defaults are these too (mapfeed.rs)
struct MapKeyRow
{
    const char* name; // In config/map_keys.txt
    const char* label;
    const char* under;
    int usual;
};

static const MapKeyRow kMapKeys[] = {
    { "size", "Mini Map or big map", "Backspace leaves an action without a key, Escape keeps it", 'L' },
    { "hide", "Hide the map", "", 'N' },
    { "next", "Next task", "", 'B' },
    { "turn", "Turn the map", "", 'O' },
    { "follow", "Follow me", "Brings the big map back to you", 'P' },
    { "up", "Level up", "On the big map", VK_PRIOR },
    { "down", "Level down", "On the big map", VK_NEXT },
};

static void DrawMapKey(Canvas& canvas, const MapKeyRow& row)
{
    static std::map<std::string, std::string> ids;
    const char* id = ids.try_emplace(row.name, std::string("mk-") + row.name).first->second.c_str();
    int key = store.MapKey(row.name, row.usual);
    bool waiting = menu.keyWaiting == id;
    if (waiting)
    {
        const int pressed = host->capturedKey();
        if (pressed != 0 && pressed != VK_LBUTTON && pressed != VK_RBUTTON && pressed != VK_MBUTTON)
        {
            // Nothing may sit on a key that already does something
            std::string taken = TakenBy(pressed);
            if (pressed == (int) ById("10476").cfg->get())
                taken = "this menu";
            for (const auto& other : kMapKeys)
                if (other.name != row.name && store.MapKey(other.name, other.usual) == pressed)
                    taken = other.label;
            if (pressed != VK_ESCAPE && pressed != VK_BACK && !taken.empty())
                refusedKey[id] = host->keyName(pressed) + " is taken: " + taken;
            else if (pressed != VK_ESCAPE)
                store.SetMapKey(row.name, key = pressed == VK_BACK ? 0 : pressed);
            StopWaitingForKey();
            waiting = false;
        }
    }

    // Two things on one key would both happen
    std::string clash = key == 0 ? std::string() : TakenBy(key);
    if (!clash.empty())
        clash = "The game already uses this key: " + clash;
    else if (key != 0 && key == (int) ById("10476").cfg->get())
        clash = "Also opens this menu";
    for (const auto& other : kMapKeys)
        if (key != 0 && clash.empty() && other.name != row.name && store.MapKey(other.name, other.usual) == key)
            clash = std::string("Same key as ") + other.label;

    RowSpec spec { id, row.label, row.under };
    spec.why = clash.empty() ? nullptr : clash.c_str();
    const auto at = Row_(canvas, spec, u(34));
    const float height = u(34);
    const float button = std::max(u(70), Ui::Measure("Change", 18).x + u(24));
    const float cap = std::min(u(300), at.width) - button - u(6);
    auto draw = ImGui::GetWindowDrawList();
    Ui::Box(draw, at.at, { cap, height }, 0, waiting ? C().flare : C().dim);
    const auto refused = refusedKey.find(id);
    const auto name = waiting                       ? std::string("Press a key")
                      : refused != refusedKey.end() ? refused->second
                      : key == 0                    ? std::string("None")
                                                    : host->keyName(key);
    Ui::TextCentred(draw, at.at, { at.at.x + cap, at.at.y + height }, waiting ? C().flare : C().bone, name.c_str(), 18,
                    Weight::SemiBold);
    ImGui::PushID(id);
    if (Ui::Button("key", { at.at.x + cap + u(6), at.at.y }, { button, height }, waiting ? "Cancel" : "Change", 18))
    {
        StopWaitingForKey();
        refusedKey.erase(id);
        if (!waiting)
        {
            menu.keyWaiting = id;
            host->captureKey(true);
        }
    }
    ImGui::PopID();
}

static void DrawMenuTab(Canvas& canvas)
{
    static const std::tuple<const char*, const char*, const char*> keys[] = {
        { "10476", "Menu key", "Opens and closes this menu. Escape keeps it, Backspace unbinds" },
        { "10477", "FPS Overlay key", "Shows or hides it" },
        { "10479", "Frame generation key", "Switches it on and off while you play" },
    };
    for (const auto& [id, name, under] : keys)
    {
        const auto at = Row_(canvas, { id, name, under }, u(42));
        KeyControl(ById(id), at.at, at.width, u(42));
    }

    for (const auto& row : kMapKeys)
        DrawMapKey(canvas, row);

    {
        auto config = Config::Instance();
        const auto at = Row_(canvas, { "10518", "Menu Scale", "Automatic fits it to your screen" }, u(28));
        float step = config->MenuScale.has_value()
                         ? std::clamp(std::round(config->MenuScale.value() * 10.0f) - 4.0f, 1.0f, 16.0f)
                         : 0.0f;
        if (BarWithValue("ms", at.at, at.width, step, 0.0f, 16.0f, 1.0f, false, [](float v)
                         { return v < 0.5f ? std::string("Automatic") : Number((v + 4.0f) * 10.0f, 1.0f) + "%"; }))
        {
            if (step < 0.5f)
                config->MenuScale.reset();
            else
                config->MenuScale = (step + 4.0f) / 10.0f;
            Changed();
        }
    }

    LookRow(canvas, "menulook", "The same as under Map and HUD");
    Row_(canvas,
         { "pad", "Gamepad",
           "LB and RB change tabs, A picks, B goes back, Y finds a setting. Left and right change a value" },
         u(42));
}

// CREDITS -----------------------------
static void DrawCredits(Canvas& canvas)
{
    static const std::pair<const char*, const char*> parts[] = {
        { "OptiScaler",
          "This menu is a changed version of OptiScaler, made for Marauders PvE, changed from 2026-12-29 on. "
          "OptiScaler does the upscaling and frame generation. The pages for the raid, crew, map and Debug, and this "
          "look, were added.\nOptiScaler is by cdozdil, FakeMichau and everyone who has worked on it: "
          "github.com/optiscaler/OptiScaler" },
        { "Licence",
          "Free software under the GNU General Public License, version 3. You may share and change it under its terms. "
          "It comes with ABSOLUTELY NO WARRANTY, as far as the law allows. Source and full licence: "
          "github.com/Zeroradiance/marauders-pve-settings" },
        { "Thanks, from OptiScaler",
          "PotatoOfDoom for CyberFSR2. Artur for DLSS Enabler and help with NVNGX. LukeFZ and Nukem for their mods and "
          "knowledge. FakeMichau, QM and TheRazerMD for support and testing. Cryio, krispy, krisshietala, Lordubuntu, "
          "scz and Veeqo for the compatibility matrix. The whole DLSS2FSR community." },
        { "Parts by others",
          "AMD FidelityFX SDK. Intel XeSS. Dear ImGui. FreeType, under the FreeType License. Microsoft Detours and the "
          "DirectX Agility SDK. spdlog, simpleini, magic_enum, unordered_dense, nlohmann json, Vulkan headers, NVIDIA "
          "NVAPI headers. The menu's font is Open Sans Condensed, under the SIL Open Font License. Their licences are "
          "in the Licenses folder of each build." },
    };
    canvas.y += u(4);
    const float full = canvas.w;
    canvas.w = std::min(canvas.w, u(900));
    for (const auto& [title, body] : parts)
    {
        canvas.y += u(14);
        Paragraph(canvas, title, C().bone, 20, Weight::SemiBold);
        Paragraph(canvas, body, C().dim, 18);
    }
    canvas.w = full;
    canvas.y += u(14);
    if (Ui::Button("wiki", { canvas.x, canvas.y }, { Ui::Measure("Open OptiScaler's wiki", 18).x + u(30), u(38) },
                   "Open OptiScaler's wiki", 18))
        host->wiki();
    canvas.y += u(38);
}

// ADVANCED ITEMS -----------------------------
// Buttons that have something behind them
static bool ButtonBuilt(const Item& item)
{
    static const char* ids[] = { "4496",    "4507",         "4518",    "4667",     "8247",    "8357",
                                 "8428",    "8671",         "7705",    "resetall", "ai-Easy", "ai-Normal",
                                 "ai-Hard", "ai-Very Hard", "f9-dump", "f9-again" };
    for (const auto id : ids)
        if (strcmp(item.id, id) == 0)
            return true;
    Live live;
    return IsLive(item, live);
}

// A button OptiScaler holds that has nothing to do now
static bool ButtonOff(const Item& item)
{
    Live live;
    return IsLive(item, live) && !live.usable;
}

static void ResetCard(const char* page, const char* title)
{
    for (const auto& entry : kPages)
    {
        if (strcmp(entry.id, page) != 0)
            continue;
        for (int c = 0; c < entry.count; c++)
        {
            if (strcmp(entry.cards[c].title, title) != 0)
                continue;
            for (int i = 0; i < entry.cards[c].count; i++)
                ResetItem(entry.cards[c].items[i]);
        }
    }
}

static void Press(const Item& item)
{
    auto config = Config::Instance();
    const std::string id = item.id;
    auto fsr = [&](float velocity, float reactive, float shading, float add, float disocclusion)
    {
        config->FsrVelocity = velocity;
        config->FsrReactiveScale = reactive;
        config->FsrShadingScale = shading;
        config->FsrAccAddPerFrame = add;
        config->FsrMinDisOccAcc = disocclusion;
        Changed();
    };
    if (id == "4496")
        fsr(0.5f, 0.333f, 0.5f, 0.333f, 0.0f);
    else if (id == "4507")
        fsr(1.0f, 0.666f, 1.0f, 0.166f, 0.0f);
    else if (id == "4518")
        fsr(1.0f, 1.0f, 1.0f, 0.333f, -0.333f);
    else if (id == "4667" || id == "8671")
        host->reinit();
    else if (id == "8247")
        ResetCard("sharp", "Neural (BaBa)");
    else if (id == "8357")
        ResetCard("sharp", "OptiSharpen");
    else if (id == "8428")
        ResetCard("sharp", "Depth Aware");
    else if (id == "7705")
    {
        config->FsrVerticalFov.reset();
        config->FsrHorizontalFov.reset();
        config->FsrCameraNear.reset();
        config->FsrCameraFar.reset();
        Changed();
    }
    else if (id == "resetall")
        store.ResetAll();
    else if (id.starts_with("ai-"))
    {
        for (const auto& difficulty : kDifficulties)
            if (id.substr(3) == difficulty.name)
                store.ApplyDifficulty(difficulty);
    }
    else if (id == "f9-dump" && item.row != nullptr)
        store.Touch(item.row->key);
    else if (id == "f9-again" && item.row != nullptr)
        store.Remove(item.row->key);
    else if (Live live; IsLive(item, live))
        WriteLive(item, 1);
}

// The button beside the gun, ammo and enemy lists
static void GiveChosen(const Item& item)
{
    const Tool* tool = ToolOf(item);
    if (tool == nullptr || tool->choice < 0)
        return;
    std::string held;
    const auto parts = Parts(item.options, held);
    const int chosen = picked[tool->choice];
    if (chosen < 0 || chosen >= (int) parts.size())
        return;
    // "9mm, 60" is the 9mm
    std::string which = tool->byName ? std::string(parts[chosen]) : std::to_string(chosen);
    which = which.substr(0, which.find(','));
    store.Command((std::string(tool->action) + " " + which).c_str());
}

// ImGui's own list, text box and colour, in the menu's font
struct Framed
{
    Framed(float height = 32.0f, float padX = 8.0f)
    {
        ImGui::PushFont(Ui::Font(Weight::Regular), Ui::FontPx(18));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,
                            ImVec2(u(padX), std::max(1.0f, std::floor((u(height) - ImGui::GetFontSize()) * 0.5f))));
    }
    ~Framed()
    {
        ImGui::PopStyleVar();
        ImGui::PopFont();
    }
};

#include "CrewSets.inl"

// Why an entry of "FG Input" can't be picked, in the order of its list; null when it can
static const char* NoInput(int index)
{
    const auto out = Config::Instance()->FGOutput.value_or_default();
    // Older ways of handing over what the entry named does
    if (index == 3) // DLSSG via Nvngx
        return "superseded by DLSSG via Streamline";
    if (index == 5) // FSR 3.0 FG
        return "superseded by FSR 3.1 FG";
    if ((index == 2 && out == FGOutput::DLSSG) || (index == 6 && out == FGOutput::XeFG))
        return "it can't also make the frames";
    if (index == 2)
    {
        // NVIDIA's three, which the launcher copies beside our mod
        const auto folder = Util::ExePath().parent_path() / L"Mods" / L"PvEMod" / L"dlls" / L"streamline";
        std::error_code error;
        for (const auto file : { L"sl.interposer.dll", L"sl.common.dll", L"sl.pcl.dll" })
            if (!std::filesystem::exists(folder / file, error))
                return "get NVIDIA's files in the launcher first";
    }
    return nullptr;
}

static void Combo(const Item& item, ImVec2 at, float width, bool dis)
{
    std::string held;
    auto parts = Parts(item.options, held);
    // AMD's versions are whatever its files offer
    if (strcmp(item.id, "4272") == 0 && host->ffxVersions != nullptr)
        parts = *host->ffxVersions;
    Live live;
    if (IsLive(item, live) && !live.options.empty())
    {
        parts.clear();
        for (const auto& option : live.options)
            parts.push_back(option.c_str());
    }
    const int chosen = Choice(item);
    std::string shown = chosen >= 0 && chosen < (int) parts.size() ? parts[chosen] : "";
    // What Auto came to, where that is known
    if (chosen == 0 && strcmp(item.id, "4402") == 0 && *host->fsr4Model != 0)
        shown += std::string(" (") + host->fsr4Model + ")";
    if (chosen == 0 && strcmp(item.id, "4348") == 0 && host->fsr4Preset >= 0)
        shown += " (Preset " + std::to_string(host->fsr4Preset) + ")";
    Framed framed;
    ImGui::SetCursorScreenPos(at);
    ImGui::SetNextItemWidth(width);
    ImGui::BeginDisabled(dis);
    if (ImGui::BeginCombo("##o", shown.c_str()))
    {
        for (int i = 0; i < (int) parts.size(); i++)
        {
            ImGui::PushID(i);
            const char* why = strcmp(item.id, "5321") == 0 ? NoInput(i) : nullptr;
            const auto label = why == nullptr ? std::string(parts[i]) : std::string(parts[i]) + " (" + why + ")";
            if (ImGui::Selectable(label.c_str(), i == chosen, why ? ImGuiSelectableFlags_Disabled : 0) && i != chosen)
                SetChoice(item, i);
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        menu.help = &item;
    ImGui::EndDisabled();
}

static void Colour(const Item& item, ImVec2 at, bool dis)
{
    Live live;
    const bool held = IsLive(item, live);
    const double value = held ? live.value : item.cfg->get();
    const unsigned rgb = std::isnan(value) ? 0 : (unsigned) value;
    float colour[3] = { ((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f };
    Framed framed;
    ImGui::SetCursorScreenPos(at);
    ImGui::BeginDisabled(dis);
    if (ImGui::ColorEdit3("##c", colour, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
    {
        unsigned out = 0;
        for (const float part : colour)
            out = (out << 8) | (unsigned) std::lround(std::clamp(part, 0.0f, 1.0f) * 255.0f);
        if (held)
            host->write(item.id, out);
        else
            item.cfg->set(out);
        Changed();
    }
    ImGui::EndDisabled();
}

// OptiScaler's ready colours side by side, the one in use has a ring
static void Swatches(const Item& item, const Live& live, ImVec2 at, float width, bool dis, bool& hovered)
{
    const int count = (int) live.swatches.size();
    if (count == 0)
        return;
    auto draw = ImGui::GetWindowDrawList();
    const float gap = u(3);
    const float side = std::floor((width - gap * (float) (count - 1)) / (float) count);
    ImGui::BeginDisabled(dis);
    for (int i = 0; i < count; i++)
    {
        const unsigned rgb = live.swatches[i];
        const ImVec2 from { at.x + (side + gap) * (float) i, at.y + std::floor((u(32) - side) * 0.5f) };
        const ImVec2 to { from.x + side, from.y + side };
        ImGui::SetCursorScreenPos(from);
        ImGui::PushID(i);
        if (ImGui::InvisibleButton("s", { side, side }))
        {
            host->write(item.id, i);
            Changed();
        }
        hovered |= ImGui::IsItemHovered() || ImGui::IsItemFocused();
        ImGui::PopID();
        const ImU32 colour = IM_COL32((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF, dis ? 90 : 255);
        draw->AddRectFilled(from, to, colour);
        if (live.value == (double) i)
            draw->AddRect(from, to, C().bone, 0.0f, 0, u(2));
    }
    ImGui::EndDisabled();
}

// A typed number or text. It counts on Enter or when the box is left.
static void TextBox(const Item& item, const Live& live, ImVec2 at, float width, bool dis)
{
    Framed framed;
    const bool typing = menu.typing == item.id;
    char shown[sizeof(menu.typed)] {};
    snprintf(shown, sizeof(shown), "%s", live.text.c_str());
    ImGui::SetCursorScreenPos(at);
    ImGui::SetNextItemWidth(width);
    ImGui::BeginDisabled(dis);
    ImGui::InputText("##t", typing ? menu.typed : shown, sizeof(menu.typed),
                     item.type == 'i' ? ImGuiInputTextFlags_CharsDecimal : ImGuiInputTextFlags_None);
    if (ImGui::IsItemActivated())
    {
        menu.typing = item.id;
        memcpy(menu.typed, shown, sizeof(shown));
    }
    if (ImGui::IsItemDeactivatedAfterEdit() && menu.typing == item.id)
    {
        host->writeText(item.id, menu.typed);
        Changed();
    }
    if (ImGui::IsItemDeactivated())
        menu.typing.clear();
    if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        menu.help = &item;
    ImGui::EndDisabled();
}

// A bar with two handles
static void RangeControl(const Item& item, ImVec2 at, float width, bool dis)
{
    const bool dragged = menu.dragged == item.id;
    float low = dragged ? menu.dragLow : store.Number(*item.row);
    float high = dragged ? menu.dragHigh : store.Number(*item.row2);
    bool letGo = false;
    const float bar = width - u(98) - u(8);
    const bool moving =
        Ui::RangeBar(item.id, at, { bar, u(28) }, low, high, item.least, item.most, item.step, dis, letGo);
    if (moving)
    {
        menu.dragged = item.id;
        menu.dragLow = low;
        menu.dragHigh = high;
    }
    // The unit once is enough
    auto first = Words(item, low);
    for (const char* unit : { " m", " s", "%", "x" })
    {
        if (first.ends_with(unit))
        {
            first.resize(first.size() - strlen(unit));
            break;
        }
    }
    const auto text = first + " to " + Words(item, high);
    Ui::TextRight(ImGui::GetWindowDrawList(), { at.x + bar, at.y }, { at.x + width, at.y + u(28) },
                  dis ? C().off : C().bone, text.c_str(), 16);
    if (letGo || (dragged && !moving))
    {
        store.SetNumber(*item.row, low);
        store.SetNumber(*item.row2, high);
        menu.dragged.clear();
    }
}

// One control of an Advanced page, at x, y with width w. Returns its height; draws nothing with dry set.
static float ItemCell(const Item& item, float x, float y, float w, bool cardDead, const char* cardTag, bool dry)
{
    auto draw = ImGui::GetWindowDrawList();
    const Why why = WhyOf(item.cond);
    bool dead = why.dead;
    const char* note = !cardDead ? why.text() : nullptr;
    bool warn = true;
    if (const char* met = Meeting(item, dead))
        note = met;
    if (strcmp(item.id, "smoothing") == 0)
    {
        dead = true;
        note = "Set it in the launcher";
        warn = false;
    }
    else if (!Built(item) && item.type != 'p' && item.type != 'f' && item.type != 'b')
    {
        dead = true;
        if (!cardDead && !why.dead)
            note = "Not built yet";
    }
    if (item.row != nullptr && !store.Found())
        dead = true;
    Live live;
    const bool held = IsLive(item, live);
    if (held && !live.usable)
    {
        dead = true;
        if (live.note != nullptr && !cardDead)
            note = live.note;
    }
    dead |= cardDead;

    const bool check = item.type == 'c' || item.type == 'r' || item.type == 'R' || item.type == 'W';
    // Debug's buttons sit where the other controls do
    const float controlWidth = check ? 0.0f : u(226);
    const float lead = check ? u(32) : 0.0f;
    const float tail = item.type == 'R' ? u(40) : 0.0f;
    const float labelWidth = std::max(u(60), w - lead - tail - controlWidth - (check ? 0.0f : u(12)));

    const char* tag = item.when == 'r' ? "Next raid" : item.when == 's' ? "Next start" : nullptr;
    if (tag != nullptr && cardTag != nullptr && strcmp(tag, cardTag) == 0)
        tag = nullptr;
    // Override Vsync waits for the next start on the DXGI route only
    if (strcmp(item.id, "10060") == 0 && ThroughVulkan())
        tag = nullptr;

    const float labelHeight = Ui::Measure(item.label, 18, Weight::Regular, labelWidth).y;
    const bool tagBelow = tag != nullptr && Ui::Measure(item.label, 18).x + u(8) + Ui::TagWidth(tag) > labelWidth;
    float text = labelHeight;
    if (note != nullptr)
        text += Ui::Measure(note, 14, Weight::Regular, labelWidth).y;
    if (tagBelow)
        text += u(22);
    float height = std::max(item.type == 'I' ? u(62) : u(36), text + u(4));
    if (item.type == 'p' && held)
        height = std::max(height, Ui::Measure(live.text.c_str(), 16, Weight::Regular, controlWidth).y + u(8));
    if (dry)
        return height;

    ImGui::PushID(item.id);
    const float middle = y + std::floor(height * 0.5f);
    const ImU32 ink = dead ? C().off : C().bone;
    if (ImGui::IsMouseHoveringRect({ x, y }, { x + w, y + height }) && ImGui::IsWindowHovered())
        menu.help = &item;

    float ty = y + std::floor((height - text) * 0.5f);
    const float tx = x + lead;
    Ui::Text(draw, { tx, ty }, ink, item.label, 18, Weight::Regular, labelWidth);
    float after = tx + std::min(Ui::Measure(item.label, 18).x, labelWidth) + u(8);
    float line = ty + std::floor((labelHeight - u(20)) * 0.5f);
    ty += labelHeight;
    if (tagBelow)
    {
        after = tx;
        line = ty;
        ty += u(22);
    }
    if (tag != nullptr)
        after += Ui::Tag(draw, { after, line }, tag) + u(8);
    if (OwnChange(item) && BackButton(item.id, after, line))
        ResetItem(item);
    if (note != nullptr)
        Ui::Text(draw, { tx, ty }, warn ? C().flare : C().dim, note, 14, Weight::Regular, labelWidth);

    const float cx = x + w - controlWidth;
    bool hovered = false;
    switch (item.type)
    {
    case 'c':
    case 'r':
    case 'R':
    case 'W':
    {
        const std::string id = item.id;
        auto config = Config::Instance();
        bool on = On(item);
        if (id == "7658")
            on = config->FsrVerticalFov.has_value();
        else if (id == "7667")
            on = config->FsrHorizontalFov.has_value();
        else if (id == "10075")
            on = Vsync() == 2;
        else if (id == "10090")
            on = Vsync() == 1;
        else if (id == "10060" && ThroughVulkan())
            on = config->VulkanPresentMode.has_value();
        if (Ui::CheckBox("b", { x, middle - u(10) }, on, dead, item.type == 'r', &hovered))
        {
            if (id == "7658")
            {
                config->FsrHorizontalFov.reset();
                config->FsrVerticalFov = config->FsrVerticalFov.value_or(60.0f);
                Changed();
            }
            else if (id == "7667")
            {
                config->FsrVerticalFov.reset();
                config->FsrHorizontalFov = config->FsrHorizontalFov.value_or(90.0f);
                Changed();
            }
            else if (id == "10075")
                TickVsync(on ? 0 : 2);
            else if (id == "10090")
                TickVsync(on ? 0 : 1);
            // Under Vulkan the override is the forced present mode, ticking keeps what the game does now
            else if (id == "10060" && ThroughVulkan())
                TickVsync(on ? 0 : State::Instance().vkGamePresentMode == 0 ? 1 : 2);
            else
                SetNumber(item, on ? 0.0 : 1.0);
        }
        if (item.type == 'R' && Ui::Button("reset", { x + w - u(30), middle - u(16) }, { u(30), u(32) }, "R", 16,
                                           dead || item.cfg == nullptr || !item.cfg->has(), &hovered))
            ResetItem(item);
        break;
    }
    case 'o':
        if (const Tool* tool = ToolOf(item); tool != nullptr && tool->choice >= 0)
        {
            const float bw = u(62);
            Combo(item, { cx, middle - u(16) }, controlWidth - bw - u(6), dead);
            if (Ui::Button("give", { cx + controlWidth - bw, middle - u(16) }, { bw, u(32) },
                           tool->choice == 2 ? "Spawn" : "Give", 16, dead))
                GiveChosen(item);
        }
        else if (Built(item) && !dead)
            Combo(item, { cx, middle - u(16) }, controlWidth, false);
        else
        {
            std::string held;
            const auto parts = Parts(item.options, held);
            const int chosen = Built(item) ? Choice(item) : (int) item.usual;
            Ui::Box(draw, { cx, middle - u(16) }, { controlWidth, u(32) }, C().back, C().line);
            if (chosen >= 0 && chosen < (int) parts.size())
                Ui::TextCut(draw, { cx + u(8), middle - u(12) }, controlWidth - u(16), C().off, parts[chosen], 18);
        }
        break;
    case 'm':
    {
        std::string held;
        const auto parts = Parts(item.options, held);
        const int pressed =
            Ui::Segments("m", { cx, middle - u(16) }, controlWidth, u(32), parts.data(), (int) parts.size(),
                         Built(item) ? Choice(item) : (int) item.usual, 0, 16, dead, 0.0f, &hovered);
        if (pressed >= 0)
            SetChoice(item, pressed);
        break;
    }
    case 's':
    {
        float value = (float) (Built(item) ? Raw(item) : item.usual);
        if (std::isnan(value))
            value = item.usual;
        if (ItemBar(item, item.id, { cx, middle - u(14) }, controlWidth, value, dead, {}, 84, 16))
            SetNumber(item, value);
        break;
    }
    case 'g':
        if (item.row != nullptr && item.row2 != nullptr)
            RangeControl(item, { cx, middle - u(14) }, controlWidth, dead);
        break;
    case 'k':
        KeyControl(item, { cx, middle - u(16) }, controlWidth, u(32));
        break;
    case 'C':
        if (item.cfg != nullptr || held)
            Colour(item, { cx + controlWidth - u(52), middle - u(16) }, dead);
        break;
    case 'I':
        if (item.cfg != nullptr)
        {
            static const char* names[] = { "Enable", "Use", "Pattern" };
            float bx = cx - u(30);
            for (int i = 0; i < 3 && item.cfg[i].get != nullptr; i++)
            {
                ImGui::PushID(i);
                const bool on = item.cfg[i].get() >= 0.5;
                if (Ui::CheckBox("n", { bx, middle - u(10) }, on, dead, false, &hovered))
                {
                    item.cfg[i].set(on ? 0.0 : 1.0);
                    Changed();
                }
                Ui::Text(draw, { bx + u(26), middle - u(11) }, ink, names[i], 16);
                bx += u(26) + Ui::Measure(names[i], 16).x + u(14);
                ImGui::PopID();
            }
        }
        break;
    case 'b':
        break; // Drawn by the box
    case 'p':
    {
        const std::string id = item.id;
        std::string shown = "Not built yet";
        bool built = true;
        if (held)
            shown = live.text;
        else if (id == "modenow")
            shown = WithoutOptiScaler() ? DirectName() : host->drawing ? host->upscalerName : "Default";
        else if (id == "4096")
            shown = WithoutOptiScaler() ? "Not told without OptiScaler"
                    : host->drawing     ? host->shownAt
                                        : "Nothing is being enlarged";
        else if (id == "f9-rate" && item.row != nullptr)
            shown = store.LastLine(item.row->key);
        else
            built = host->status && host->status(item.label, shown);
        const float down = Ui::Measure(shown.c_str(), 16, Weight::Regular, controlWidth).y;
        Ui::Text(draw, { cx, middle - std::floor(down * 0.5f) }, built ? C().bone : C().off, shown.c_str(), 16,
                 Weight::Regular, controlWidth);
        break;
    }
    case 'f':
    {
        const ImVec2 lamp { cx + controlWidth - u(8), middle };
        std::string state;
        if (host->status && host->status(item.label, state) && state != "0")
            draw->AddCircleFilled(lamp, u(5), state == "w" ? C().flare : C().patina);
        else
            draw->AddCircle(lamp, u(5), C().off);
        break;
    }
    case 't':
    case 'i':
        if (held)
            TextBox(item, live, { cx, middle - u(16) }, controlWidth, dead);
        else
            Ui::Box(draw, { cx, middle - u(16) }, { controlWidth, u(32) }, C().back, C().line);
        break;
    case 'w':
        if (held)
            Swatches(item, live, { cx, middle - u(16) }, controlWidth, dead, hovered);
        break;
    default:
        break;
    }
    if (hovered)
        menu.help = &item;
    ImGui::PopID();
    return height;
}

// One cell of a table: a number to pull, with a line at its foot
static void Cell(const Item* item, const Row* row, float x, float y, float w, bool dis)
{
    if (item == nullptr || row == nullptr)
        return;
    auto draw = ImGui::GetWindowDrawList();
    const std::string id = row->id;
    float value = menu.dragged == id ? menu.dragLow : store.Number(*row);
    dis |= !store.Found();

    ImGui::PushID(row->id);
    Ui::Box(draw, { x, y }, { w, u(30) }, C().back, C().line);
    const float part = std::clamp((value - item->least) / std::max(item->most - item->least, 0.0001f), 0.0f, 1.0f);
    draw->AddRectFilled({ x, y + u(26) }, { x + w * part, y + u(30) }, dis ? C().offMain : C().flare);

    std::string safe; // ImGui reads it as a format
    for (const char letter : Words(*item, value))
    {
        safe += letter;
        if (letter == '%')
            safe += '%';
    }

    ImGui::PushFont(Ui::Font(Weight::Regular), Ui::FontPx(16));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,
                        ImVec2(0.0f, std::max(0.0f, std::floor((u(28) - ImGui::GetFontSize()) * 0.5f))));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, 0);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, Ui::Fade(C().flare, 0.12f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, Ui::Fade(C().flare, 0.2f));
    ImGui::SetCursorScreenPos({ x, y });
    ImGui::SetNextItemWidth(w);
    ImGui::BeginDisabled(dis);
    const float speed = std::max(item->step * 0.25f, (item->most - item->least) / 300.0f);
    if (ImGui::DragFloat("##v", &value, speed, item->least, item->most, safe.c_str(),
                         ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoRoundToFormat | ImGuiSliderFlags_NoInput))
    {
        menu.dragged = id;
        menu.dragLow = value;
    }
    if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        menu.help = item;
    if (ImGui::IsItemDeactivatedAfterEdit() && menu.dragged == id)
    {
        store.SetNumber(*row, item->least + std::round((menu.dragLow - item->least) / item->step) * item->step);
        menu.dragged.clear();
    }
    ImGui::EndDisabled();
    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(2);
    ImGui::PopFont();
    ImGui::PopID();
}

static const Item* ItemOf(const Card& card, const std::string& id)
{
    for (int i = 0; i < card.count; i++)
        if (id == card.items[i].id)
            return &card.items[i];
    return nullptr;
}

// Soldiers, elite guards, bosses and rivals side by side; the personalities; crew at level 1 and 5
static void DrawTable(Canvas& canvas, const Card& card, bool dead)
{
    const std::string kind = card.kind;
    std::vector<const char*> heads;
    if (kind == "kinds")
        heads = { "Soldiers", "Elite guards", "Bosses", "Rival crews" };
    else if (kind == "people")
        heads = { "Boldness", "Stays in the open", "Runs to check noises" };
    else
        heads = { "Crew level 1", "Crew level 5" };

    const float first = std::floor(canvas.w * 0.34f);
    const float column = std::floor((canvas.w - first) / (float) heads.size());
    const float wide = column - u(12);
    canvas.y += u(6);
    for (int i = 0; i < (int) heads.size(); i++)
        Ui::Text(canvas.draw, { canvas.x + first + column * i + u(6), canvas.y }, C().bone, heads[i], 17,
                 Weight::SemiBold);
    canvas.y += Ui::Measure("A", 17).y + u(4);

    auto lineOf = [&](const char* name, const char* under, const std::string& id)
    {
        const float height = *under != 0 ? u(44) : u(36);
        Line(canvas.draw, canvas.x, canvas.y, canvas.w, Ui::Fade(C().line, 0.55f));
        Hot(canvas, id.c_str(), canvas.y, height);
        Ui::Text(canvas.draw, { canvas.x + u(6), canvas.y + (*under != 0 ? u(2) : u(6)) }, dead ? C().off : C().bone,
                 name, 17);
        Ui::Text(canvas.draw, { canvas.x + u(6), canvas.y + u(23) }, C().dim, under, 14);
        return height;
    };
    auto place = [&](int i) { return canvas.x + first + column * (float) i + u(6); };

    if (kind == "kinds")
    {
        static const char* kinds[] = { "Soldiers", "Guards", "Bosses", "Rivals" };
        static const std::tuple<const char*, const char*, const char*> lines[] = {
            { "miss", "How often they miss", "Lower = better shots" },
            { "reaction", "Time to shoot after spotting you", "Fastest and slowest" },
            { "spotTime", "Time to spot you", "1 = normal, higher = slower" },
            { "sight", "How far they see", "" },
            { "halfAngle", "How wide they see", "To each side" },
            { "hearing", "How well they hear", "1 = normal" },
            { "dispersion", "How badly they place a sound", "0 = they know exactly where you are" },
            { "strafe", "Speed sideways and backwards", "1 = as fast as forwards" },
        };
        for (const auto& [key, name, under] : lines)
        {
            const float height = lineOf(name, under, std::string("Soldiers:") + key);
            for (int i = 0; i < 4; i++)
            {
                const Item* item = ItemOf(card, std::string(kinds[i]) + ":" + key);
                if (item == nullptr)
                    continue;
                const float y = canvas.y + std::floor((height - u(30)) * 0.5f);
                if (item->type == 'g')
                {
                    const float half = std::floor((wide - u(4)) * 0.5f);
                    Cell(item, item->row, place(i), y, half, dead);
                    Cell(item, item->row2, place(i) + half + u(4), y, half, dead);
                }
                else
                    Cell(item, item->row, place(i), y, wide, dead);
            }
            canvas.y += height;
        }
    }
    else if (kind == "people")
    {
        static const std::pair<const char*, const char*> people[] = {
            { "Timmy", "Timid" },       { "Coward", "Cowardly" },          { "Rat", "Sneaky" },
            { "Normal", "Steady" },     { "SnappingTurtle", "Defensive" }, { "Chad", "Aggressive" },
            { "GigaChad", "Fearless" }, { "Wreckless", "Reckless" },
        };
        static const char* keys[] = { "aggression", "holdGround", "sprintSearch" };
        Paragraph(canvas,
                  "Boldness: less cover, more pushing. Stays in the open: fights longer without cover. Runs to check "
                  "noises: the chance, else they walk",
                  C().dim, 14);
        for (const auto& [key, name] : people)
        {
            const std::string any = std::string("Personalities:") + key + ":";
            const float height = lineOf(name, "", any + keys[0]);
            for (int i = 0; i < 3; i++)
            {
                const Item* item = ItemOf(card, any + keys[i]);
                if (item != nullptr)
                    Cell(item, item->row, place(i), canvas.y + u(3), wide, dead);
            }
            canvas.y += height;
        }
    }
    else
    {
        for (int i = 0; i + 1 < card.count; i += 2)
        {
            std::string name = card.items[i].label;
            for (const char* cut : { ", crew level 1", " at crew level 1", " compared to rivals" })
            {
                if (const auto at = name.find(cut); at != std::string::npos)
                    name.erase(at, strlen(cut));
            }
            const bool skill = std::string(card.items[i].label).find("skill") != std::string::npos;
            const float height =
                lineOf(name.c_str(), skill ? "0% = beginner, 100% = expert" : "1 = the same as a rival, lower = better",
                       card.items[i].id);
            for (int c = 0; c < 2; c++)
                Cell(&card.items[i + c], card.items[i + c].row, place(c), canvas.y + u(7), wide, dead);
            canvas.y += height;
        }
    }
}

// The pictures without HUD that OptiFG found, each can be left out
static void DrawHudless(Canvas& canvas, const Card& card, bool dead)
{
    Live live;
    if (!host->read || !host->read("11968", live) || live.options.empty())
        Paragraph(canvas, "None found yet", C().dim, 15);

    for (int i = 0; i < (int) live.options.size(); i++)
    {
        const bool used = i < (int) live.swatches.size() && live.swatches[i] != 0;
        ImGui::PushID(i);
        Ui::TextCut(canvas.draw, { canvas.x, canvas.y + u(6) }, canvas.w - u(130), used && !dead ? C().bone : C().off,
                    live.options[i].c_str(), 16);
        if (Ui::Button("use", { canvas.x + canvas.w - u(120), canvas.y }, { u(120), u(32) },
                       used ? "Disable" : "Enable", 16, dead))
        {
            host->write("11983", i);
            Changed();
        }
        ImGui::PopID();
        canvas.y += u(36);
    }

    const Item* clear = ItemOf(card, "11994");
    if (clear != nullptr)
    {
        ImGui::PushID(clear->id);
        if (Ui::Button("b", { canvas.x, canvas.y }, { u(100), u(32) }, clear->label, 18, dead || live.options.empty()))
            host->write("11994", 1);
        ImGui::PopID();
        canvas.y += u(32);
    }
}

// Lists OptiScaler fills, a line each
static void DrawLines(Canvas& canvas, const Card& card, bool dead)
{
    for (int i = 0; i < card.count; i++)
    {
        const Item& item = card.items[i];
        Live live;
        if (!IsLive(item, live))
            continue;
        Paragraph(canvas, item.label, dead ? C().off : C().bone, 17);
        if (live.options.empty())
            Paragraph(canvas, "None", C().dim, 15);
        for (const auto& line : live.options)
            Paragraph(canvas, line.c_str(), C().dim, 15);
        canvas.y += u(6);
    }
}

// A box of a page: a line, its title, its settings in two columns, its buttons at the foot
static void DrawCard(Canvas& canvas, const Card& card, bool debug)
{
    auto draw = canvas.draw;
    Line(draw, canvas.x, canvas.y, canvas.w, C().line);
    canvas.y += u(11);

    const Why why = WhyOf(card.cond);
    const bool dead = why.dead;

    // A tag all of them share stands at the box's title
    const char* cardTag = nullptr;
    if (card.count > 0 && card.items[0].when != 0)
    {
        cardTag = card.items[0].when == 'r' ? "Next raid" : "Next start";
        for (int i = 1; i < card.count; i++)
            if (card.items[i].when != card.items[0].when)
                cardTag = nullptr;
    }

    if (*card.title != 0)
    {
        const auto taken =
            Ui::Text(draw, { canvas.x, canvas.y }, dead ? C().off : C().bone, card.title, 18, Weight::SemiBold);
        if (cardTag != nullptr)
            Ui::Tag(draw, { canvas.x + taken.x + u(8), canvas.y + std::floor((taken.y - u(20)) * 0.5f) }, cardTag);
        canvas.y += taken.y;
    }
    if (why.text() != nullptr)
        Paragraph(canvas, why.text(), C().flare, 15);
    canvas.y += u(7);

    if (strcmp(card.kind, "hudless") == 0)
    {
        DrawHudless(canvas, card, dead);
        canvas.y += u(14);
        return;
    }

    if (strcmp(card.kind, "sets") == 0)
    {
        DrawSets(canvas);
        canvas.y += u(14);
        return;
    }

    if (strcmp(card.kind, "lines") == 0)
    {
        DrawLines(canvas, card, dead);
        canvas.y += u(14);
        return;
    }

    if (*card.kind != 0)
    {
        DrawTable(canvas, card, dead);
        canvas.y += u(14);
        return;
    }

    const float gap = u(34);
    const float width = std::floor((canvas.w - gap) / 2.0f);
    int column = 0;
    float tallest = 0.0f;
    bool buttons = false;
    for (int i = 0; i < card.count; i++)
    {
        const Item& item = card.items[i];
        if (strcmp(item.id, "pve-direct") == 0 && !WithoutOptiScaler())
            continue;
        if (item.type == 'b' && !debug)
        {
            buttons = true;
            continue;
        }
        const float x = canvas.x + (width + gap) * (float) column;
        const float height = ItemCell(item, x, canvas.y, width, dead, cardTag, true);
        if (menu.hot == item.id && host->nowMs < menu.hotUntil)
        {
            const Canvas one { draw, x, canvas.y, width };
            Hot(one, item.id, canvas.y, height);
        }
        ItemCell(item, x, canvas.y, width, dead, cardTag, false);
        if (item.type == 'b')
        {
            // Debug's tools have their words on the left and the button on the right
            const bool built = ButtonBuilt(item);
            const float bw = u(120);
            ImGui::PushID(item.id);
            if (Ui::Button("do", { x + width - bw, canvas.y + u(2) }, { bw, u(32) }, built ? "Go" : "Not built yet", 16,
                           !built || ButtonOff(item) || !store.Found()))
                Press(item);
            ImGui::PopID();
        }
        tallest = std::max(tallest, height);
        if (++column >= 2)
        {
            column = 0;
            canvas.y += tallest + u(5);
            tallest = 0.0f;
        }
    }
    if (column != 0)
        canvas.y += tallest + u(5);

    if (buttons)
    {
        canvas.y += u(4);
        float x = canvas.x;
        bool unbuilt = false;
        for (int i = 0; i < card.count; i++)
        {
            const Item& item = card.items[i];
            if (item.type != 'b')
                continue;
            const float bw = Ui::Measure(item.label, 18).x + u(24);
            if (x + bw > canvas.x + canvas.w)
            {
                x = canvas.x;
                canvas.y += u(38);
            }
            const bool built = ButtonBuilt(item);
            unbuilt |= !built;
            bool hovered = false;
            const bool off = !built || dead || ButtonOff(item) || (item.row != nullptr && !store.Found());
            ImGui::PushID(item.id);
            if (Ui::Button("b", { x, canvas.y }, { bw, u(32) }, item.label, 18, off, &hovered))
                Press(item);
            ImGui::PopID();
            if (hovered)
                menu.help = &item;
            x += bw + u(6);
        }
        canvas.y += u(32);
        if (unbuilt)
            Paragraph(canvas, "The dimmed buttons are not built yet", C().dim, 14);
    }
    canvas.y += u(14);
}

// DEBUG -----------------------------
// The mod's own keys. F1-F8 are the game's voice lines, so no mod key goes there
static void DrawModKeys(Canvas& canvas)
{
    static const std::pair<const char*, const char*> keys[] = {
        { "F9", "These test tools" },
        { "F10", "PvE settings (lobby and raids; also PVE > SETTINGS)" },
        { "F1-F8", "The game's own voice lines (NPCs hear them)" },
        { "N", "Minimap on or off" },
        { "L", "Minimap: full overview and back" },
        { "+ / -", "Minimap: zoom in or out" },
        { "O", "Minimap: turn the full overview" },
        { "B", "Minimap: follow the next task" },
        { "K", "Stash: quick-move the item under the mouse" },
        { "H", "Raid: your crew holds where they are, or follows you again" },
        { "G", "Raid: your crew goes where you aim and holds there" },
        { "J", "Stash: discard the item under the mouse (press twice)" },
        { "Shift", "Held, at the Rustbucket's helm: boost" },
        { "F", "By an armed station mine, with a ToolKit: defuse" },
        { "R", "At the helm by a space mine: defuse" },
    };
    Line(canvas.draw, canvas.x, canvas.y, canvas.w, C().line);
    canvas.y += u(11);
    canvas.y += Ui::Text(canvas.draw, { canvas.x, canvas.y }, C().bone, "Keys", 18, Weight::SemiBold).y + u(7);
    for (const auto& [key, does] : keys)
    {
        Ui::Text(canvas.draw, { canvas.x, canvas.y }, C().flare, key, 16);
        canvas.y += Ui::Text(canvas.draw, { canvas.x + u(80), canvas.y }, C().bone, does, 16).y + u(3);
    }
    canvas.y += u(14);
}

static void DrawDebug(Canvas& canvas, bool faults)
{
    canvas.y += u(4);
    if (!faults)
    {
        Paragraph(canvas, "F9 opens this page. Most tools need you on foot in a raid; one that can't be used says why here",
                  C().dim, 16);
        canvas.y += u(8);
        // What the last tool did, or why it did nothing
        const std::string said = store.LastLine("bridge/debug_said");
        if (!said.empty())
        {
            Paragraph(canvas, said.c_str(), C().flare, 18);
            canvas.y += u(8);
        }
    }
    for (const auto& card : kDebugCards)
    {
        if ((strncmp(card.title, "Finding", 7) == 0) != faults)
            continue;
        ImGui::PushID(card.title);
        DrawCard(canvas, card, true);
        ImGui::PopID();
    }
    if (!faults)
        DrawModKeys(canvas);
    if (faults)
    {
        static Item items[4];
        static bool made = false;
        if (!made)
        {
            made = true;
            static const std::pair<const char*, const char*> views[] = { { "4445", "The upscaler's" },
                                                                         { "5522", "What it takes for the HUD" },
                                                                         { "5957", "FSR frame generation" },
                                                                         { "6285", "XeFG" } };
            for (int i = 0; i < 4; i++)
            {
                items[i] = ById(views[i].first);
                items[i].label = views[i].second;
            }
        }
        static const Card card { "Working views, drawn over the game", "", "", items, 4 };
        ImGui::PushID("views");
        DrawCard(canvas, card, false);
        ImGui::PopID();
    }
}

// FINDING A SETTING -----------------------------
static std::string Small(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return (char) std::tolower(c); });
    return text;
}

static const std::vector<Entry>& Index()
{
    static std::vector<Entry> all;
    if (!all.empty())
        return all;

    auto add = [&](std::string label, std::string where, std::string help, const std::string& more, int tab, int mode,
                   const char* page, const char* row)
    {
        auto words = Small(label + " " + where + " " + help + " " + more);
        all.push_back({ std::move(label), std::move(where), std::move(help), std::move(words), tab, mode, page, row });
    };

    struct Basic
    {
        int tab;
        const char* row;
        const char* label;
        const char* help;
        const char* more;
    };
    static const Basic basic[] = {
        { TabPicture, "q", "Quality", "How large the game draws", "size preset native balanced performance custom" },
        { TabMenu, "mk-follow", "Map keys", "The keys for the map", "minimap follow level task turn hide" },
        { TabPicture, "with", "Upscale with", "OptiScaler or the built-in upscalers", "optiscaler builtin backend" },
        { TabPicture, "up", "Upscaler", "What enlarges the picture", "fsr dlss xess" },
        { TabPicture, "in", "Upscaler Input", "How our mod sends the picture to OptiScaler", "fsr dlss xess" },
        { TabPicture, "sharp", "Sharpness", "0 is none", "sharpen blurry" },
        { TabPicture, "edges", "Texture filtering", "Calmer shimmers less", "shimmer flicker mipmap" },
        { TabPicture, "Features:FOV", "Field of view", "How wide you see", "fov" },
        { TabPicture, "Features:MOTION_BLUR", "Motion blur", "Smears the picture as you turn", "" },
        { TabPicture, "Features:FP_MASK", "First-person mask", "The mask and goggles", "vr" },
        { TabRate, "lim", "FPS Limit", "", "fps cap unlimited smoothing 120" },
        { TabRate, "vs", "V-Sync", "", "vsync tearing" },
        { TabRate, "lat", "Low latency", "Less delay between your mouse and the screen", "reflex delay lag" },
        { TabRate, "fg", "Frame generation", "A made frame after each drawn one", "fsr xefg dlssg optifg" },
        { TabRate, "hud", "HUDFix", "Set by itself from the frame generation input", "hudfix ghost" },
        { TabRate, "dx", "DirectX", "", "11 12" },
        { TabRate, "fps", "FPS Overlay", "", "fps counter overlay" },
        { TabRate, "fpspos", "FPS Overlay Position", "Which corner it sits in", "fps counter overlay corner move" },
        { TabRaid, "dif", "Difficulty", "", "easy normal hard" },
        { TabRaid, "length", "Raid length", "", "time" },
        { TabRaid, "gate", "Space gate arrives", "", "space gate" },
        { TabRaid, "condition", "Raid conditions", "", "conditions event" },
        { TabRaid, "Spawns:CREWS", "Rival crews", "", "enemies" },
        { TabRaid, "Crews:BARON", "Red Baron", "", "" },
        { TabRaid, "Loot:FLOOR_LOOT", "Floor loot", "", "floor" },
        { TabRaid, "Loot:BODY_LOOT", "Loot on bodies", "", "" },
        { TabRaid, "Features:KEEP_PROGRESS_ON_DEATH", "Keep contract progress when you die", "", "" },
        { TabCrew, "crew-list", "Your crew", "Who comes, works the guns, or is let go", "dismiss gunner" },
        { TabCrew, "hire", "Looking for work", "Hire a crewmate", "recruit" },
        { TabCrew, "crew-orders", "Orders", "Hold, follow, go there", "order h g" },
        { TabMap, "Features:MINIMAP", "Minimap and full map", "", "" },
        { TabMap, "maplook", "Theme", "", "theme hull chart scope" },
        { TabMap, "mapsize", "Mini Map size", "", "" },
        { TabMap, "Features:CREW_HUD", "Crew Health", "", "health" },
        { TabMap, "Features:HINTS", "First-time hints", "", "" },
        { TabMap, "Features:DEATH_SCREEN", "Death screen", "", "" },
        { TabMenu, "10476", "Menu key", "Opens and closes this menu", "home insert" },
        { TabMenu, "10518", "Menu Scale", "", "scale" },
    };
    for (const auto& entry : basic)
        add(entry.label, kTabNames[entry.tab], entry.help, entry.more, entry.tab, 0, "", entry.row);
    add("Credits and licence", "System, Credits", "", "gpl optiscaler source thanks", TabMenu, 2, "", "");

    // Read-outs last
    for (int readOuts = 0; readOuts < 2; readOuts++)
    {
        for (const auto& page : kPages)
        {
            int tab = 0;
            while (tab < TabCount - 1 && strcmp(kTabIds[tab], page.tab) != 0)
                tab++;
            for (int c = 0; c < page.count; c++)
            {
                for (int i = 0; i < page.cards[c].count; i++)
                {
                    const Item& item = page.cards[c].items[i];
                    if ((item.type == 'f' || item.type == 'p') != (readOuts == 1) || item.id[0] == 'x')
                        continue;
                    add(item.label, std::string(kTabNames[tab]) + ", Advanced, " + page.name, item.help,
                        std::string(page.cards[c].title) + " " + (item.row != nullptr ? item.row->key : "") + " " +
                            item.options,
                        tab, 1, page.id, item.id);
                }
            }
        }
    }
    if (DebugOn())
    {
        for (const auto& card : kDebugCards)
        {
            const bool faults = strncmp(card.title, "Finding", 7) == 0;
            for (int i = 0; i < card.count; i++)
                add(card.items[i].label, faults ? "Debug, Fault finding" : "Debug, Test tools", card.items[i].help,
                    std::string(card.title) + " f9", TabDebug, faults ? 1 : 0, "", card.items[i].id);
        }
    }
    return all;
}

static void Go(const Entry& entry)
{
    menu.tab = entry.tab;
    menu.mode[entry.tab] = entry.mode;
    if (*entry.page != 0)
        menu.page[entry.tab] = entry.page;
    menu.hot = entry.row;
    menu.hotUntil = host->nowMs + 4000.0;
    menu.scrollToHot = true;
    menu.query[0] = 0;
}

static const std::vector<const Entry*>& Search()
{
    static std::vector<const Entry*> found;
    static std::string last;
    if (last == menu.query)
        return found;
    last = menu.query;
    found.clear();

    std::vector<std::string> wanted;
    std::stringstream in(Small(menu.query));
    for (std::string word; in >> word;)
        wanted.push_back(word);
    if (wanted.empty())
        return found;

    auto all = [&](const std::string& text)
    {
        return std::all_of(wanted.begin(), wanted.end(),
                           [&](const std::string& word) { return text.find(word) != std::string::npos; });
    };
    std::vector<std::pair<int, const Entry*>> hits;
    for (const auto& entry : Index())
    {
        if (!all(entry.words))
            continue;
        const int score = (all(Small(entry.label)) ? 0 : 1) + (*entry.page != 0 || entry.tab == TabDebug ? 2 : 0);
        hits.push_back({ score, &entry });
    }
    std::stable_sort(hits.begin(), hits.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (const auto& hit : hits)
        found.push_back(hit.second);
    return found;
}

// A result's name, with the first word searched for in orange
static void Marked(ImDrawList* draw, ImVec2 at, float width, const std::string& label)
{
    std::stringstream in(Small(menu.query));
    std::string word;
    in >> word;
    const auto found = word.empty() ? std::string::npos : Small(label).find(word);
    if (found == std::string::npos || Ui::Measure(label.c_str(), 19, Weight::SemiBold).x > width)
    {
        Ui::TextCut(draw, at, width, C().bone, label.c_str(), 19, Weight::SemiBold);
        return;
    }
    const std::string parts[] = { label.substr(0, found), label.substr(found, word.size()),
                                  label.substr(found + word.size()) };
    for (int i = 0; i < 3; i++)
        at.x += Ui::Text(draw, at, i == 1 ? C().flare : C().bone, parts[i].c_str(), 19, Weight::SemiBold).x;
}

static void DrawResults(Canvas& canvas, bool enter)
{
    const auto& hits = Search();
    canvas.y += u(8);
    if (hits.empty())
    {
        const std::string text = std::string("Nothing found for \"") + menu.query + "\"";
        Paragraph(canvas, text.c_str(), C().bone, 19);
        Paragraph(canvas, "Try another word, such as size, delay, loot or HUD. OptiScaler's own names work too",
                  C().dim, 16);
        return;
    }
    if (enter)
    {
        Go(*hits[0]);
        return;
    }

    char text[64];
    snprintf(text, sizeof(text), "%zu found. Basic settings come first", hits.size());
    Paragraph(canvas, text, C().dim, 16);
    canvas.y += u(8);

    const size_t shown = std::min<size_t>(hits.size(), 80);
    for (size_t i = 0; i < shown; i++)
    {
        const Entry& entry = *hits[i];
        const float height = u(52);
        ImGui::PushID((int) i);
        const auto hit = Ui::Area("hit", { canvas.x, canvas.y }, { canvas.w, height });
        ImGui::PopID();
        Line(canvas.draw, canvas.x, canvas.y, canvas.w, C().line);
        if (hit.hovered || hit.focused || i == 0)
            Ui::Box(canvas.draw, { canvas.x, canvas.y }, { canvas.w, height }, C().on);
        if (i == 0)
            canvas.draw->AddRectFilled({ canvas.x, canvas.y }, { canvas.x + u(4), canvas.y + height }, C().flare);
        const float left = canvas.w - u(330 + 150 + 32);
        Marked(canvas.draw, { canvas.x + u(10), canvas.y + u(4) }, left, entry.label);
        Ui::TextCut(canvas.draw, { canvas.x + u(10), canvas.y + u(29) }, left, C().dim, entry.help.c_str(), 15);
        Ui::TextCut(canvas.draw, { canvas.x + left + u(16), canvas.y + u(16) }, u(330), C().dim, entry.where.c_str(),
                    15);
        if (const Item* item = *entry.row != 0 ? FindItem(entry.row) : nullptr;
            item != nullptr && Built(*item) && item->type != 'b' && item->type != 'p' && item->type != 'I')
        {
            const auto value = ValueText(*item);
            Ui::TextRight(canvas.draw, { canvas.x, canvas.y }, { canvas.x + canvas.w - u(10), canvas.y + height },
                          C().bone, value.c_str(), 16);
        }
        if (hit.pressed)
        {
            Go(entry);
            return;
        }
        canvas.y += height;
    }
    if (hits.size() > shown)
        Paragraph(canvas, "Type another word to narrow it down", C().dim, 16);
}

// THE FRAME -----------------------------
static const char* const* ModeNames(int tab, int& count)
{
    static const char* usual[] = { "Basic", "Advanced" };
    static const char* debug[] = { "Test tools", "Fault finding" };
    static const char* own[] = { "Keys and theme", "Advanced", "Credits" };
    count = tab == TabMenu ? 3 : 2;
    return tab == TabDebug ? debug : tab == TabMenu ? own : usual;
}

// Header and stripe. True when Enter was pressed in the search box.
static bool DrawHeader(ImDrawList* draw, ImVec2 at)
{
    const float width = ImGui::GetWindowWidth();
    const float height = u(76);
    draw->AddRectFilledMultiColor(at, { at.x + width, at.y + height }, C().top1, C().top1, C().top2, C().top2);

    // The logo: letters placed one by one, in orange behind and in bone in front
    {
        const char* word = "MARAUDERS";
        const float spacing = u(4.3f);
        float wide = -spacing;
        for (const char* letter = word; *letter != 0; letter++)
        {
            const char one[2] = { *letter, 0 };
            wide += Ui::Measure(one, 33, Weight::ExtraBold).x + spacing;
        }
        const float left = at.x + u(24);
        float x = left + std::floor((u(216) - wide) * 0.5f);
        const float top = at.y + u(9);
        for (const char* letter = word; *letter != 0; letter++)
        {
            const char one[2] = { *letter, 0 };
            Ui::Text(draw, { x + u(2), top + u(1) }, C().flare, one, 33, Weight::ExtraBold);
            const auto taken = Ui::Text(draw, { x, top }, C().bone, one, 33, Weight::ExtraBold);
            x += taken.x + spacing;
        }
        const char* under = "OFFLINE PvE";
        float underWide = -u(4);
        for (const char* letter = under; *letter != 0; letter++)
        {
            const char one[2] = { *letter, 0 };
            underWide += Ui::Measure(one, 12.5f, Weight::SemiBold).x + u(4);
        }
        float ux = left + std::floor((u(216) - underWide) * 0.5f);
        const float uy = at.y + u(52);
        Line(draw, left, uy + u(9), ux - left - u(10), C().flare);
        for (const char* letter = under; *letter != 0; letter++)
        {
            const char one[2] = { *letter, 0 };
            const auto taken = Ui::Text(draw, { ux, uy }, C().flare, one, 12.5f, Weight::SemiBold);
            ux += taken.x + u(4);
        }
        Line(draw, ux + u(6), uy + u(9), left + u(216) - ux - u(6), C().flare);
    }

    // Tabs
    float x = at.x + u(24 + 216 + 20);
    const bool searching = menu.query[0] != 0;
    auto pad = [&](const char* name)
    {
        const ImVec2 from { x, at.y + u(26) };
        Ui::Box(draw, from, { u(28), u(24) }, 0, C().dim);
        Ui::TextCentred(draw, from, { from.x + u(28), from.y + u(24) }, C().bone, name, 14, Weight::SemiBold);
        x += u(32);
    };
    if (menu.pad)
        pad("LB");
    ImGui::PushID("tabs");
    for (int i = 0; i < TabCount; i++)
    {
        if (i == TabDebug && !DebugOn())
            continue;
        const float wide = Ui::Measure(kTabNames[i], 21, Weight::SemiBold).x + u(menu.pad ? 24 : 32);
        ImGui::PushID(i);
        const auto hit = Ui::Area("tab", { x, at.y }, { wide, height });
        ImGui::PopID();
        const bool on = menu.tab == i && !searching;
        Ui::TextCentred(draw, { x, at.y }, { x + wide, at.y + height }, on || hit.hovered ? C().bone : C().dim,
                        kTabNames[i], 21, Weight::SemiBold);
        if (on)
            draw->AddRectFilled({ x, at.y + height - u(16) }, { x + wide, at.y + height - u(13) }, C().flare);
        if (hit.pressed)
        {
            menu.tab = i;
            menu.query[0] = 0;
            menu.scrollTop = true;
        }
        x += wide;
    }
    ImGui::PopID();
    if (menu.pad)
        pad("RB");

    // Find a setting
    bool enter = false;
    {
        const float wide = u(220);
        const float fx = at.x + width - wide - u(22);
        const bool act = menu.query[0] != 0;
        Framed framed(38.0f, 10.0f);
        if (act)
            ImGui::PushStyleColor(ImGuiCol_Border, C().flare);
        ImGui::SetCursorScreenPos({ fx, at.y + u(19) });
        ImGui::SetNextItemWidth(wide);
        if (menu.focusFind)
        {
            ImGui::SetKeyboardFocusHere();
            menu.focusFind = false;
        }
        enter =
            ImGui::InputTextWithHint("##find", menu.pad ? "Y: find" : "Find a setting", menu.query, sizeof(menu.query),
                                     ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_EscapeClearsAll);
        if (act)
            ImGui::PopStyleColor();
    }

    // Stripe
    const float sy = at.y + height;
    draw->AddRectFilled({ at.x, sy }, { at.x + width, sy + u(5) }, C().gap);
    draw->PushClipRect({ at.x, sy }, { at.x + width, sy + u(5) }, true);
    const float period = std::max(4.0f, 28.0f * Ui::Scale());
    for (float sx = at.x - u(5); sx < at.x + width; sx += period)
        draw->AddQuadFilled({ sx + u(5), sy }, { sx + u(19), sy }, { sx + u(14), sy + u(5) }, { sx, sy + u(5) },
                            C().flare);
    draw->PopClipRect();
    return enter;
}

static void DrawSubBar(ImDrawList* draw, ImVec2 at)
{
    const float width = ImGui::GetWindowWidth();
    const float height = u(52);
    draw->AddRectFilled(at, { at.x + width, at.y + height }, C().rail);
    Line(draw, at.x, at.y + height - 1.0f, width, C().line);

    static constexpr std::pair<const char*, const char*> about[TabCount] = {
        { "Upscaling and picture settings for this PC.", "" },
        { "How smooth it runs.", "Only on this PC." },
        { "How hard the raid is.",
          "The host's settings count for everyone. Changes count from the next game start, unless marked." },
        { "Who flies with you.",
          "Settings count from the next game start. Hiring counts from the next raid, orders at once." },
        { "What is on your screen in a raid.", "Only on this PC." },
        { "For testing.", "With others in the raid, only the host should use these." },
        { "Keys, theme and credits.", "" },
    };
    const bool searching = menu.query[0] != 0;
    const char* lead = searching ? "Finding a setting." : about[menu.tab].first;
    const char* rest = searching ? "Pick one to go there" : about[menu.tab].second;

    const float ty = at.y + std::floor((height - Ui::Measure("A", 17).y) * 0.5f);
    const auto taken = Ui::Text(draw, { at.x + u(28), ty }, C().bone, lead, 17, Weight::SemiBold);

    int count = 0;
    const char* const* names = ModeNames(menu.tab, count);
    float wide[3] {};
    float total = 0.0f;
    for (int i = 0; i < count; i++)
    {
        wide[i] = Ui::Measure(names[i], 17, Weight::SemiBold).x + u(36);
        total += wide[i];
    }
    const float right = at.x + width - u(28);
    Ui::TextCut(draw, { at.x + u(28) + taken.x + u(5), ty }, right - total - u(20) - (at.x + u(33) + taken.x), C().dim,
                rest, 17);

    const float by = at.y + u(9);
    if (searching)
    {
        if (Ui::Button("clear", { right - u(90), by }, { u(90), u(34) }, "Clear", 17))
            menu.query[0] = 0;
        return;
    }
    float x = right - total;
    ImGui::PushID("modes");
    for (int i = 0; i < count; i++)
    {
        const bool on = menu.mode[menu.tab] == i;
        ImGui::PushID(i);
        const auto hit = Ui::Area("mode", { x, by }, { wide[i], u(34) });
        ImGui::PopID();
        Ui::Box(draw, { x, by }, { wide[i], u(34) }, on ? C().flare : C().back,
                on || hit.hovered || hit.focused ? C().flare : C().line);
        Ui::TextCentred(draw, { x, by }, { x + wide[i], by + u(34) }, on ? C().ink : C().bone, names[i], 17,
                        Weight::SemiBold);
        if (hit.pressed)
        {
            menu.mode[menu.tab] = i;
            menu.scrollTop = true;
        }
        x += wide[i] - 1.0f;
    }
    ImGui::PopID();
}

static const Page* CurrentPage()
{
    const Page* first = nullptr;
    for (const auto& page : kPages)
    {
        if (strcmp(page.tab, kTabIds[menu.tab]) != 0)
            continue;
        if (first == nullptr)
            first = &page;
        if (menu.page[menu.tab] != nullptr && strcmp(menu.page[menu.tab], page.id) == 0)
            return &page;
    }
    return first;
}

static int ChangedOn(const Page& page)
{
    // Kept until the files are read again
    static unsigned version = 0;
    static int counts[std::size(kPages)];
    if (version != store.Version())
    {
        version = store.Version();
        for (int p = 0; p < (int) std::size(kPages); p++)
        {
            counts[p] = 0;
            for (int c = 0; c < kPages[p].count; c++)
                for (int i = 0; i < kPages[p].cards[c].count; i++)
                    counts[p] += OwnChange(kPages[p].cards[c].items[i]) ? 1 : 0;
        }
    }
    return counts[&page - kPages];
}

static void DrawRail()
{
    auto canvas = Begin(0, 4);
    const float width = ImGui::GetContentRegionAvail().x;
    const char* group = "";
    const Page* current = CurrentPage();
    for (const auto& page : kPages)
    {
        if (strcmp(page.tab, kTabIds[menu.tab]) != 0)
            continue;
        if (strcmp(group, page.group) != 0)
        {
            group = page.group;
            canvas.y += u(12);
            canvas.y += Ui::Text(canvas.draw, { canvas.x + u(18), canvas.y }, C().flare, group, 15).y + u(3);
        }
        // A long name wraps rather than being cut
        const float room = width - u(42);
        const float height = Ui::Measure(page.name, 19, Weight::Regular, room).y + u(10);
        ImGui::PushID(page.id);
        const auto hit = Ui::Area("rail", { canvas.x, canvas.y }, { width, height });
        ImGui::PopID();
        const bool on = &page == current;
        if (on)
        {
            Ui::Box(canvas.draw, { canvas.x, canvas.y }, { width, height }, C().on);
            canvas.draw->AddRectFilled({ canvas.x, canvas.y }, { canvas.x + u(4), canvas.y + height }, C().flare);
        }
        Ui::Text(canvas.draw, { canvas.x + u(18), canvas.y + u(5) }, on || hit.hovered ? C().bone : C().dim, page.name,
                 19, Weight::Regular, room);
        if (const int changed = ChangedOn(page); changed > 0)
        {
            const auto number = std::to_string(changed);
            Ui::TextRight(canvas.draw, { canvas.x, canvas.y }, { canvas.x + width - u(14), canvas.y + height },
                          C().flare, number.c_str(), 15);
        }
        if (hit.pressed)
        {
            menu.page[menu.tab] = page.id;
            menu.scrollTop = true;
        }
        canvas.y += height;
    }
    End(canvas, 14);
}

// Which cards of our pages make up each box of OptiScaler's "Boxes to show". No title: every card of the page.
struct BoxCard
{
    const char* box;
    const char* page;
    const char* card;
};

static constexpr BoxCard kBoxCards[] = {
    { "upscaler", "upscaler", nullptr },
    { "upscaler", "dlss", nullptr },
    { "sharpness", "sharp", nullptr },
    { "upscale_ratio", "size", "Upscale ratio override" },
    { "output_scaling", "size", "Output scaling" },
    { "shader_times", "status", "GPU time per shader" },
    { "magnifier", "magnifier", nullptr },
    { "fg_selection", "fg", nullptr },
    { "fg_fsrfg", "fsrfg", nullptr },
    { "fg_xefg", "xefg", nullptr },
    { "fg_dlssg", "dlssg", "DLSSG settings" },
    { "fg_flipmeter", "dlssg", "Flip Meter settings" },
    { "fg_reprojection", "reproj", nullptr },
    { "fg_optifg", "optifg", nullptr },
    { "fg_nvngx", "dlssg", "Nvngx FG replacement" },
    { "fg_nvngx", "dlssg", "Dispatch flags" },
    { "framerate", "rate", "Frame rate" },
    { "framerate", "rate", "VRR frame cap calculator" },
    { "low_latency", "latency", nullptr },
    { "vsync", "rate", "V-Sync" },
    { "mipmap", "textures", "Mipmap bias" },
    { "mipmap", "textures", "Mipmap calculator" },
    { "anisotropy", "textures", "Anisotropic filtering" },
    { "init_flags", "fixes", "Init Flags" },
    { "init_flags", "fixes", "Reactive mask" },
    { "fsr_common", "fixes", "FSR Common Settings" },
    { "fsr_common", "fixes", "FoV & Camera Values" },
    { "upscaler_inputs", "inputs", "Upscaler Inputs" },
    { "spoofing", "inputs", "Spoofing" },
    { "plugins", "inputs", "Startup" },
    { "shaders_limits", "inputs", "Shaders" },
    { "barriers", "barriers", "Resource Barriers" },
    { "root_signatures", "barriers", "Root Signatures" },
    { "menu_scale", "menu", "Size" },
    { "theme", "menu", "Theme and color" },
    { "fps_overlay", "overlay", nullptr },
    { "fps_overlay", "look", nullptr },
    { "keybinds", "menu", "Keys" },
    { "active_quirks", "inputs", "Active Quirks" },
    { "loaded_asi_plugins", "inputs", "Loaded ASI Plugins" },
    { "status_system", "status", "System" },
    { "status_detected", "status", "Detected" },
    { "status_hooks", "status", "Hooks" },
    { "status_init", "status", "Init flags in use" },
    { "logging", "status", "Logging" },
};

// The picked boxes. As OptiScaler does, one whose feature is not in use is left out.
static void DrawPicked(Canvas& canvas)
{
    if (!On("11081"))
        return;

    Live picked;
    if (!host->read || !host->read("custom", picked))
        return;

    bool drawn = false;
    for (const auto& box : picked.options)
    {
        for (const auto& wanted : kBoxCards)
        {
            if (box != wanted.box)
                continue;
            for (const auto& page : kPages)
            {
                if (strcmp(page.id, wanted.page) != 0)
                    continue;
                for (int c = 0; c < page.count; c++)
                {
                    const Card& card = page.cards[c];
                    if ((wanted.card != nullptr && strcmp(card.title, wanted.card) != 0) || WhyOf(card.cond).dead)
                        continue;
                    ImGui::PushID(page.id);
                    ImGui::PushID(c);
                    DrawCard(canvas, card, false);
                    ImGui::PopID();
                    ImGui::PopID();
                    drawn = true;
                }
            }
        }
    }

    if (!drawn)
    {
        Paragraph(canvas,
                  picked.options.empty() ? "Nothing picked yet, tick the boxes above"
                                         : "None of the picked boxes are available right now",
                  C().dim, 16);
        canvas.y += u(8);
    }
}

static void DrawAdvanced(const Page& page)
{
    auto canvas = Begin(24, 14);
    const float buttonWidth = Ui::Measure("Reset this page", 16).x + u(24);
    if (Ui::Button("resetpage", { canvas.x + canvas.w - buttonWidth, canvas.y }, { buttonWidth, u(32) },
                   "Reset this page", 16))
        menu.popup = Popup::ResetPage;
    Paragraph(canvas, page.name, C().bone, 23, Weight::SemiBold);
    Paragraph(canvas, page.about, C().dim, 16);
    canvas.y += u(8);
    for (int c = 0; c < page.count; c++)
    {
        ImGui::PushID(c);
        DrawCard(canvas, page.cards[c], false);
        ImGui::PopID();
    }
    // The ticked boxes come under the list they are ticked in
    if (strcmp(page.id, "custom") == 0)
        DrawPicked(canvas);
    End(canvas, 22);
}

static bool OnPage(const Page& page, const Item* item)
{
    for (int c = 0; c < page.count; c++)
        for (int i = 0; i < page.cards[c].count; i++)
            if (&page.cards[c].items[i] == item)
                return true;
    return false;
}

// Says in plain words what the control pointed at does
static void DrawHelpLine(ImDrawList* draw, ImVec2 at, const Page& page)
{
    const float width = ImGui::GetWindowWidth();
    const float height = u(48);
    draw->AddRectFilled(at, { at.x + width, at.y + height }, C().hull);
    Line(draw, at.x, at.y, width, C().line);

    static const Item* last = nullptr;
    if (menu.help != nullptr)
        last = menu.help;
    // Only of the page on screen; the Custom page shows boxes of other pages
    const bool here = last != nullptr && (OnPage(page, last) || strcmp(page.id, "custom") == 0);
    const Item* item = here ? last : nullptr;
    for (int c = 0; c < page.count && item == nullptr; c++)
        for (int i = 0; i < page.cards[c].count && item == nullptr; i++)
            if (*page.cards[c].items[i].help != 0)
                item = &page.cards[c].items[i];
    if (item == nullptr)
        return;

    std::string usual;
    if (item->row != nullptr || item->cfg != nullptr)
    {
        if (item->type == 'c' || item->type == 'R')
            usual = item->usual >= 0.5f ? "On" : "Off";
        else if (item->type == 'o' || item->type == 'm')
        {
            std::string held;
            const auto parts = Parts(item->options, held);
            const int index = (int) item->usual;
            if (index >= 0 && index < (int) parts.size())
                usual = parts[index];
        }
        else if (item->type == 's')
            usual = Words(*item, item->usual);
        else if (item->type == 'g' && item->row != nullptr && item->row2 != nullptr)
            usual = Words(*item, item->row->usual) + " to " + Words(*item, item->row2->usual);
    }
    if (!usual.empty())
        usual = usual.rfind("Default", 0) == 0 ? usual : "Default: " + usual;
    if (item->when != 0)
        usual += std::string(usual.empty() ? "" : ". ") +
                 (item->when == 'r' ? "Counts from the next raid" : "Counts from the next start");

    const float ty = at.y + std::floor((height - Ui::Measure("A", 17).y) * 0.5f);
    const auto name = Ui::Text(draw, { at.x + u(24), ty }, C().bone, item->label, 17, Weight::SemiBold);
    const float right = usual.empty() ? 0.0f : Ui::Measure(usual.c_str(), 16).x + u(14);
    Ui::TextCut(draw, { at.x + u(24) + name.x + u(14), ty }, width - name.x - right - u(62), C().dim, item->help, 17);
    if (!usual.empty())
        Ui::TextRight(draw, { at.x, at.y }, { at.x + width - u(24), at.y + height }, C().dim, usual.c_str(), 16);
}

// Back to the usual, what the Basic page shows
static void ResetBasic()
{
    auto config = Config::Instance();
    auto reset = [](std::initializer_list<const char*> ids)
    {
        for (const auto id : ids)
            ResetItem(ById(id));
    };
    switch (menu.tab)
    {
    case TabPicture:
        PickQuality(1);
        SetFeed(0);
        config->OverrideSharpness.reset();
        config->Sharpness.reset();
        SetEdges(0);
        reset({ "Features:FOV", "Features:MOTION_BLUR", "Features:FP_MASK" });
        Changed();
        break;
    case TabRate:
        SetLimit(0);
        SetVsync(0);
        config->FN_ForceReflex.reset();
        PickMaker(0);
        config->FGHUDFix.reset();
        config->ShowFps.reset();
        config->FpsOverlayType.reset();
        SetChoice(ById("directx"), 0);
        Changed();
        break;
    case TabRaid:
        reset({ "length", "gate", "condition", "Spawns:CREWS", "Crews:BARON", "Loot:FLOOR_LOOT", "Loot:BODY_LOOT",
                "Features:KEEP_PROGRESS_ON_DEATH" });
        break;
    case TabCrew:
        reset({ "Your crew:FOLLOW_NEAR", "Your crew:BASE_HP" });
        break;
    case TabMap:
        reset({ "Features:MINIMAP", "maplook", "mapsize", "mapsolid", "mapminimal", "Features:MAP_TASKS",
                "Features:CREW_HUD", "Features:HINTS", "Features:DEATH_SCREEN" });
        break;
    case TabMenu:
        reset({ "10476", "10477", "10479", "maplook" });
        config->MenuScale.reset();
        Changed();
        break;
    default:
        break;
    }
}

// The last frames as a line
static float Graph(ImDrawList* draw, float x, float y, const float* values, int count, float narrowest = 4.0f)
{
    float least = values[0];
    float most = values[0];
    for (int i = 1; i < count; i++)
    {
        least = std::min(least, values[i]);
        most = std::max(most, values[i]);
    }
    const float span = std::max(most - least, narrowest);
    const float height = u(24);
    ImVec2 points[46];
    count = std::min(count, 46);
    for (int i = 0; i < count; i++)
        points[i] = { x + 2.4f * Ui::Scale() * (float) i,
                      y + height - 2.0f - (values[i] - least) / span * (height - 4.0f) };
    draw->AddPolyline(points, count, C().flare, 0, std::max(1.0f, 2.0f * Ui::Scale()));
    return u(110);
}

// What the foot's second row has to say
static bool FootSpeaks() { return !store.Trouble().empty() || !menu.waiting.empty() || menu.pad; }

static void DrawFoot(ImDrawList* draw, ImVec2 at, float height)
{
    const float width = ImGui::GetWindowWidth();
    draw->AddRectFilled(at, { at.x + width, at.y + height }, C().rail);
    Line(draw, at.x, at.y, width, C().line);

    // The buttons, at the right of the live line
    const float by = at.y + u(8);
    const float right = at.x + width - u(24);
    const float closeWidth = Ui::Measure("Close", 19, Weight::SemiBold).x + u(48);
    const bool close = Ui::CutButton("close", { right - closeWidth, by }, { closeWidth, u(38) }, "Close", 19, true);
    float end = right - closeWidth - u(16);

    const bool basic = menu.query[0] == 0 && menu.mode[menu.tab] == 0 && menu.tab != TabDebug;
    if (basic)
    {
        const float resetWidth = Ui::Measure("Reset this page", 18).x + u(28);
        if (Ui::Button("reset", { right - closeWidth - u(8) - resetWidth, by }, { resetWidth, u(38) },
                       "Reset this page", 18))
            menu.popup = Popup::ResetPage;
        end -= resetWidth + u(8);
    }

    // The live line
    float x = at.x + u(24);
    const float y = at.y + u(17);
    auto part = [&](const char* under, const char* value)
    {
        const float wide = (*under != 0 ? Ui::Measure(under, 15).x + u(6) : 0.0f) + Ui::Measure(value, 17).x;
        if (x + wide > end)
            return;
        if (*under != 0)
            x += Ui::Text(draw, { x, y + u(2) }, C().dim, under, 15).x + u(6);
        x += Ui::Text(draw, { x, y }, C().bone, value, 17).x + u(20);
    };
    char text[96];
    const bool direct = WithoutOptiScaler();
    part("", direct ? DirectName() : host->drawing ? host->upscalerName : "No upscaler");
    if (host->drawing && !direct)
        part("Render", host->drawsAt);
    part("DirectX", host->dx12 ? "12" : "11");
    static const char* outputs[] = { "Off", "FSR", "DLSS", "XeFG", "Reprojection", "Flip Meter" };
    // Selected is not working: from the "Upscaler" input there are no frames unless OptiScaler is upscaling
    const bool starved = host->fgRunning != 0 && (direct || !host->drawing) &&
                         InputFor(Config::Instance()->FGOutput.value_or_default()) == FGInput::Upscaler;
    const char* stopped = direct ? "off: needs OptiScaler upscaling" : "off: no upscaler running";
    part("Frame generation", starved ? stopped : outputs[std::clamp(host->fgRunning, 0, 5)]);
    // What is in use now, not what is chosen: whose timing is listened to, and what cuts the delay
    if (Live from, to; host->read && host->read("7893", from) && host->read("7897", to))
        part("Low latency", (from.text + " to " + to.text).c_str());
    snprintf(text, sizeof(text), "%.1f ms, %.0f fps", host->frameMs, host->fps);
    part("Frame", text);
    if (x + u(110) <= end)
        x += Graph(draw, x, y, host->frames, 46) + u(20);
    // Its last times, one a frame while the menu is open
    static float times[46] {};
    if (host->upscalerMs >= 0.0f && !direct)
    {
        std::copy(times + 1, times + 46, times);
        times[45] = host->upscalerMs;
        snprintf(text, sizeof(text), "%.2f ms", host->upscalerMs);
        part("Upscaler", text);
        if (x + u(110) <= end)
            Graph(draw, x, y, times, 46, 0.2f);
    }

    // What waits and what went wrong, a row of its own
    const float ay = at.y + u(50);
    float tx = at.x + u(24);
    const float ty = ay + std::floor((u(34) - Ui::Measure("A", 16).y) * 0.5f);
    if (!store.Trouble().empty())
        Ui::Text(draw, { tx, ty }, C().flare, store.Trouble().c_str(), 16);
    else if (!menu.waiting.empty())
    {
        const size_t count = menu.waiting.size();
        snprintf(text, sizeof(text), "%zu change%s for the next game start", count, count == 1 ? " waits" : "s wait");
        tx += Ui::Text(draw, { tx, ty }, C().flare, text, 16).x + u(10);
        if (Ui::Button("show", { tx, ay + u(3) }, { u(70), u(28) }, "Show", 16))
            menu.popup = Popup::Todo;
    }
    else if (menu.pad)
    {
        static const std::pair<const char*, const char*> signs[] = { { "A", "Change" },
                                                                     { "B", "Close" },
                                                                     { "Y", "Find" } };
        for (const auto& [sign, words] : signs)
        {
            draw->AddCircle({ tx + u(13), ay + u(17) }, u(12), C().dim);
            Ui::TextCentred(draw, { tx, ay + u(5) }, { tx + u(26), ay + u(29) }, C().bone, sign, 14, Weight::SemiBold);
            tx += u(32);
            tx += Ui::Text(draw, { tx, ty }, C().dim, words, 16).x + u(14);
        }
    }

    if (close)
        host->close();
}

// The question box over the page
static void DrawPopup()
{
    if (menu.popup == Popup::None)
    {
        menu.popupOpen = false;
        return;
    }
    if (!menu.popupOpen)
    {
        ImGui::OpenPopup("##ask");
        menu.popupOpen = true;
    }

    const auto window = ImGui::GetWindowPos();
    const auto size = ImGui::GetWindowSize();
    ImGui::SetNextWindowPos({ window.x + size.x * 0.5f, window.y + size.y * 0.5f }, ImGuiCond_Always, { 0.5f, 0.5f });
    ImGui::SetNextWindowSize({ u(600), 0.0f });
    ImGui::PushStyleColor(ImGuiCol_ModalWindowDimBg, IM_COL32(10, 7, 6, 184));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);

    bool done = false;
    if (ImGui::BeginPopupModal("##ask", nullptr,
                               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize |
                                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings))
    {
        const auto at = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddRectFilled(at, { at.x + u(600), at.y + u(4) }, C().flare);
        Canvas canvas { ImGui::GetWindowDrawList(), at.x + u(24), at.y + u(24), u(552) };

        std::string title;
        std::string words;
        std::string yes;
        std::string no = "Keep mine";
        if (menu.popup == Popup::Difficulty)
        {
            title = std::string("Use ") + kDifficulties[menu.asked].name + "?";
            words = "It sets how everyone fights. The settings you changed yourself go back to default first.";
            yes = std::string("Use ") + kDifficulties[menu.asked].name;
        }
        else if (menu.popup == Popup::ResetPage)
        {
            title = "Reset this page?";
            words = "Every setting on it goes back to default.";
            yes = "Reset it";
        }
        else if (menu.popup == Popup::DeleteSet)
        {
            title = "Delete " + menu.askedName + "?";
            words = "The saved set is gone for good. Your settings now stay as they are.";
            yes = "Delete it";
            no = "Keep it";
        }
        else if (menu.popup == Popup::Dismiss)
        {
            title = "Let " + menu.askedName + " go?";
            words = "They leave your crew for good.";
            yes = "Let them go";
            no = "Keep them";
        }
        else
        {
            title = "Waiting for the next game start";
            yes = "Fine";
            no = "Undo these";
        }

        Paragraph(canvas, title.c_str(), C().bone, 22, Weight::SemiBold);
        canvas.y += u(6);
        if (!words.empty())
            Paragraph(canvas, words.c_str(), C().dim, 18);
        if (menu.popup == Popup::Todo)
        {
            for (const auto& waiting : menu.waiting)
            {
                Line(canvas.draw, canvas.x, canvas.y, canvas.w, C().line);
                canvas.y += u(7);
                const float line = Ui::Measure("A", 18).y;
                Ui::Text(canvas.draw, { canvas.x, canvas.y }, C().bone, waiting.name.c_str(), 18);
                const auto value = waiting.from + " now, then " + waiting.to;
                Ui::TextRight(canvas.draw, { canvas.x, canvas.y }, { canvas.x + canvas.w, canvas.y + line }, C().dim,
                              value.c_str(), 18);
                canvas.y += line + u(7);
            }
        }
        canvas.y += u(16);

        const float yesWidth = Ui::Measure(yes.c_str(), 19, Weight::SemiBold).x + u(36);
        const float noWidth = Ui::Measure(no.c_str(), 18).x + u(36);
        if (Ui::CutButton("yes", { canvas.x, canvas.y }, { yesWidth, u(40) }, yes.c_str(), 19, true))
        {
            if (menu.popup == Popup::Difficulty)
                store.ApplyDifficulty(kDifficulties[menu.asked]);
            else if (menu.popup == Popup::DeleteSet)
            {
                if (store.DeleteSet(menu.askedName))
                    menu.setNote = "Deleted " + menu.askedName;
            }
            else if (menu.popup == Popup::Dismiss)
                CrewOrder("dismiss " + menu.askedId);
            else if (menu.popup == Popup::ResetPage)
            {
                if (menu.mode[menu.tab] == 0)
                    ResetBasic();
                else if (const Page* page = CurrentPage())
                {
                    for (int c = 0; c < page->count; c++)
                        for (int i = 0; i < page->cards[c].count; i++)
                            ResetItem(page->cards[c].items[i]);
                }
            }
            done = true;
        }
        if (Ui::Button("no", { canvas.x + yesWidth + u(8), canvas.y }, { noWidth, u(40) }, no.c_str(), 18))
        {
            if (menu.popup == Popup::Todo)
            {
                // A copy: undoing changes the list
                const auto waiting = menu.waiting;
                for (const auto& one : waiting)
                    one.undo();
                menu.waiting.clear();
            }
            done = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Escape) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight))
            done = true;
        ImGui::SetCursorScreenPos({ at.x, canvas.y + u(40) + u(22) });
        ImGui::Dummy({ u(600), 1.0f });
        if (done)
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    else
        done = true;

    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();
    if (done)
    {
        menu.popup = Popup::None;
        menu.popupOpen = false;
    }
}

static void PadInput()
{
    static const ImGuiKey keys[] = { ImGuiKey_GamepadL1,       ImGuiKey_GamepadR1,        ImGuiKey_GamepadFaceUp,
                                     ImGuiKey_GamepadFaceDown, ImGuiKey_GamepadFaceRight, ImGuiKey_GamepadDpadUp,
                                     ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadDpadLeft,  ImGuiKey_GamepadDpadRight,
                                     ImGuiKey_GamepadLStickUp, ImGuiKey_GamepadLStickDown };
    auto& io = ImGui::GetIO();
    for (const auto key : keys)
        if (ImGui::IsKeyDown(key))
            menu.pad = true;
    if (io.MouseDelta.x != 0.0f || io.MouseDelta.y != 0.0f || io.MouseDown[0])
        menu.pad = false;

    if (menu.popup != Popup::None || ImGui::IsAnyItemActive() || menu.keyWaiting != nullptr)
        return;
    const int step = ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false)   ? -1
                     : ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false) ? 1
                                                                      : 0;
    if (step != 0)
    {
        menu.tab = (menu.tab + step + TabCount) % TabCount;
        if (menu.tab == TabDebug && !DebugOn())
            menu.tab = (menu.tab + step + TabCount) % TabCount;
        menu.query[0] = 0;
        menu.scrollTop = true;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false))
        menu.focusFind = true;
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) &&
        !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId))
    {
        if (menu.query[0] != 0)
            menu.query[0] = 0;
        else
            host->close();
    }
}

// WHAT OPTISCALER CALLS -----------------------------
static constexpr float kDesignWidth = 1280.0f;
static constexpr float kHeader = 76.0f + 5.0f + 52.0f;
static constexpr float kMiddle = 848.0f;
static constexpr float kFoot = 54.0f;
static constexpr float kFootNote = 34.0f; // A second row, only while there is something to say

static float ScaleFor(const ImVec2& screen, float userScale)
{
    float scale = screen.y / 1440.0f * (userScale > 0.0f ? userScale : 1.0f);
    // The whole window stays on the screen
    scale = std::min({ scale, (screen.x - 20.0f) / kDesignWidth, (screen.y - 20.0f) / (kHeader + kMiddle + kFoot) });
    return std::max(scale, 0.45f);
}

ImVec2 WindowSize(const ImVec2& screen, float userScale)
{
    Ui::SetScale(ScaleFor(screen, userScale));
    return { u(kDesignWidth), u(kHeader) + u(kMiddle) + u(kFoot) };
}

void LoadFonts() { Ui::LoadFonts(); }
void ForgetFonts() { Ui::ForgetFonts(); }

static constexpr int kColors = 21;
static constexpr int kVars = 10;

void PushLook(double nowMs, float userScale)
{
    FindFolder();
    store.Refresh(nowMs);

    static unsigned version = 0;
    if (version != store.Version())
    {
        version = store.Version();
        static const Row look = []
        {
            Row row {};
            row.type = 'o';
            row.keep = Keep::File;
            row.key = "config/map_look.txt";
            row.values = "hull|chart|scope";
            return row;
        }();
        Ui::SetLook(store.Choice(look));
    }
    Ui::SetScale(ScaleFor(ImGui::GetIO().DisplaySize, userScale));

    const auto& c = C();
    const std::pair<ImGuiCol, ImU32> colors[kColors] = {
        { ImGuiCol_Text, c.bone },
        { ImGuiCol_TextDisabled, c.dim },
        { ImGuiCol_WindowBg, c.hull },
        { ImGuiCol_ChildBg, 0 },
        { ImGuiCol_PopupBg, c.hull },
        { ImGuiCol_Border, c.line },
        { ImGuiCol_FrameBg, c.back },
        { ImGuiCol_FrameBgHovered, c.back },
        { ImGuiCol_FrameBgActive, c.on },
        { ImGuiCol_ScrollbarBg, 0 },
        { ImGuiCol_ScrollbarGrab, c.edge },
        { ImGuiCol_ScrollbarGrabHovered, c.flare },
        { ImGuiCol_ScrollbarGrabActive, c.flare },
        { ImGuiCol_Button, c.back },
        { ImGuiCol_ButtonHovered, c.on },
        { ImGuiCol_ButtonActive, c.on },
        { ImGuiCol_Header, c.on },
        { ImGuiCol_HeaderHovered, c.on },
        { ImGuiCol_HeaderActive, c.on },
        { ImGuiCol_NavCursor, c.patina },
        { ImGuiCol_TextSelectedBg, Ui::Fade(c.flare, 0.35f) },
    };
    for (const auto& [slot, color] : colors)
        ImGui::PushStyleColor(slot, color);

    // Square, like a plate, and nothing between the parts but what the design draws
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(u(8), u(4)));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, std::max(6.0f, u(10)));
}

void PopLook()
{
    ImGui::PopStyleVar(kVars);
    ImGui::PopStyleColor(kColors);
}

bool DebugKey(bool open)
{
    FindFolder();
    if (!DebugOn())
        return false;
    if (open && menu.tab == TabDebug)
        return true;
    menu.tab = TabDebug;
    menu.query[0] = 0;
    menu.scrollTop = true;
    return !open;
}

void OpenPage(const char* tab, const char* page)
{
    for (int i = 0; i < TabCount; i++)
    {
        if (strcmp(kTabIds[i], tab) != 0)
            continue;
        menu.tab = i;
        menu.mode[i] = 1;
        for (const auto& entry : kPages)
            if (strcmp(entry.id, page) == 0)
                menu.page[i] = entry.id;
    }
}

void Closed(const std::function<void()>& save)
{
    if (menu.dirty)
    {
        save();
        menu.dirty = false;
    }
    menu.popup = Popup::None;
    menu.popupOpen = false;
    menu.dragged.clear();
    menu.keyWaiting = nullptr;
}

void Draw(Host& given)
{
    host = &given;
    // OptiScaler's own hotkeys and files can change it too
    HoldBorderless();
    PadInput();

    const auto at = ImGui::GetWindowPos();
    const auto size = ImGui::GetWindowSize();
    auto draw = ImGui::GetWindowDrawList();
    menu.help = nullptr;

    const bool enter = DrawHeader(draw, at);
    const bool searching = menu.query[0] != 0 && Small(menu.query).find_first_not_of(' ') != std::string::npos;
    DrawSubBar(draw, { at.x, at.y + u(76) + u(5) });

    const float top = at.y + u(76) + u(5) + u(52);
    const float foot = u(kFoot) + (FootSpeaks() ? u(kFootNote) : 0.0f);
    const float middle = at.y + size.y - foot - top;
    const bool advanced = !searching && menu.mode[menu.tab] == 1 && menu.tab != TabDebug;
    const Page* page = advanced ? CurrentPage() : nullptr;
    const float helpLine = page != nullptr ? u(48) : 0.0f;

    ImGui::PushID(menu.tab);
    if (page != nullptr)
    {
        const float rail = u(214);
        draw->AddRectFilled({ at.x, top }, { at.x + rail, top + middle - helpLine }, C().rail);
        draw->AddRectFilled({ at.x + rail - 1.0f, top }, { at.x + rail, top + middle - helpLine }, C().line);
        ImGui::SetCursorScreenPos({ at.x, top });
        ImGui::BeginChild("rail", { rail - 1.0f, middle - helpLine }, ImGuiChildFlags_NavFlattened);
        DrawRail();
        ImGui::EndChild();

        page = CurrentPage();
        ImGui::SetCursorScreenPos({ at.x + rail, top });
        ImGui::PushID(page->id);
        if (menu.scrollTop)
            ImGui::SetNextWindowScroll({ 0.0f, 0.0f });
        ImGui::BeginChild("page", { size.x - rail - 1.0f, middle - helpLine }, ImGuiChildFlags_NavFlattened);
        DrawAdvanced(*page);
        ImGui::EndChild();
        ImGui::PopID();
    }
    else
    {
        ImGui::SetCursorScreenPos({ at.x, top });
        ImGui::PushID(searching ? 100 : menu.mode[menu.tab]);
        if (menu.scrollTop)
            ImGui::SetNextWindowScroll({ 0.0f, 0.0f });
        ImGui::BeginChild("middle", { size.x - 1.0f, middle }, ImGuiChildFlags_NavFlattened);
        auto canvas = Begin(28, 4);
        // The tab and the mode may change while drawing; the next frame shows the new one
        const int tab = menu.tab;
        const int mode = menu.mode[tab];
        if (searching)
            DrawResults(canvas, enter);
        else if (tab == TabDebug)
            DrawDebug(canvas, mode == 1);
        else if (tab == TabMenu && mode == 2)
            DrawCredits(canvas);
        else
        {
            switch (tab)
            {
            case TabPicture:
                DrawPicture(canvas);
                break;
            case TabRate:
                DrawRate(canvas);
                break;
            case TabRaid:
                DrawRaid(canvas);
                break;
            case TabCrew:
                DrawCrew(canvas);
                break;
            case TabMap:
                DrawMap(canvas);
                break;
            default:
                DrawMenuTab(canvas);
                break;
            }
        }
        End(canvas, 8);
        ImGui::EndChild();
        ImGui::PopID();
    }
    menu.scrollTop = false;
    ImGui::PopID();

    if (page != nullptr)
        DrawHelpLine(draw, { at.x, top + middle - helpLine }, *page);
    DrawFoot(draw, { at.x, at.y + size.y - foot }, foot);
    DrawPopup();

    // Everything saves by itself, a second after the last change
    if (menu.dirty && given.nowMs - menu.changedAt > 1000.0 && !ImGui::IsAnyItemActive())
    {
        given.save();
        menu.dirty = false;
    }
    host = nullptr;
}
} // namespace Marauders
