// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#include "pch.h"
#include "MaraudersMenu.h"
#include "PveStore.h"

#include <Config.h>
#include <State.h>
#include <Util.h>

#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <sstream>

namespace Marauders
{
struct Found
{
    const char* label;
    const char* page;
    const char* card;
    const char* more;
};

#include "PveRows.inl"

enum Tab
{
    TabPicture,
    TabPve,
    TabOptiScaler,
    TabDebug,
    TabCredits,
    TabCount,
};

static constexpr const char* kTabs[TabCount] = { "Picture", "PvE", "OptiScaler", "Debug", "Credits" };
static constexpr const char* FramesPage = "frames";
static constexpr const char* PresetsPage = "presets";
static constexpr const char* DebugPage = "debug";

static Store store;
static bool looked = false;
static int tab = TabPicture;
static std::string pvePage = FramesPage;
static std::string optiPage = "upscaler";
static char query[96] {};
static std::string target; // The row a search result leads to
static double targetUntil = 0.0;
static bool scrollToTarget = false;
static bool unsaved = false;
static bool customSize = false;
static std::string draggedRow;
static float draggedValue = 0.0f;
static int lookColors = 0;

// LOOK -----------------------------
struct Palette
{
    ImVec4 back, plate, line, text, dim, accent, good, ink;
};

static ImVec4 Rgb(uint32_t rgb, float alpha = 1.0f)
{
    return { ((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, alpha };
}

static const Palette& Colors()
{
    // Hull plate, field chart and helm scope, as the map has them
    static const Palette palettes[] = {
        { Rgb(0x110d0d), Rgb(0x1c1716), Rgb(0x46332e), Rgb(0xece3d3), Rgb(0xb0a196), Rgb(0xff8a24), Rgb(0x7fbf8f),
          Rgb(0x170c02) },
        { Rgb(0xdcd1b0), Rgb(0xcfc3a1), Rgb(0x9a8c6c), Rgb(0x221c14), Rgb(0x4a402e), Rgb(0xa3271c), Rgb(0x2f6b3b),
          Rgb(0xf3ecd8) },
        { Rgb(0x0c1512), Rgb(0x15130e), Rgb(0x4f4028), Rgb(0xf0e2b6), Rgb(0xc9c2a8), Rgb(0xffb347), Rgb(0x8fe0b0),
          Rgb(0x1d1406) },
    };
    static const Row look = []
    {
        Row row {};
        row.type = 'o';
        row.keep = Keep::File;
        row.key = "config/map_look.txt";
        row.values = "hull|chart|scope";
        return row;
    }();
    return palettes[std::clamp(store.Choice(look), 0, 2)];
}

static ImVec4 Fade(ImVec4 color, float alpha)
{
    color.w = alpha;
    return color;
}

static ImVec4 Mix(const ImVec4& a, const ImVec4& b, float t)
{
    return { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, 1.0f };
}

void PushLook(double nowMs, float scale)
{
    if (!looked)
    {
        looked = true;
        if (store.Find(Util::DllPath().parent_path()) || store.Find(Util::ExePath().parent_path()))
            LOG_INFO("Marauders menu: our mod's folder was found");
        else
            LOG_WARN("Marauders menu: our mod's folder was not found, PvE settings can't be changed");
    }
    store.Refresh(nowMs);

    const auto& c = Colors();
    const auto raised = Mix(c.plate, c.text, 0.08f);
    const auto lifted = Mix(c.plate, c.accent, 0.28f);
    const std::pair<ImGuiCol, ImVec4> colors[] = {
        { ImGuiCol_Text, c.text },
        { ImGuiCol_TextDisabled, c.dim },
        { ImGuiCol_WindowBg, Fade(c.plate, 0.95f) },
        { ImGuiCol_ChildBg, Fade(c.back, 0.0f) },
        { ImGuiCol_PopupBg, Fade(c.back, 0.99f) },
        { ImGuiCol_Border, c.line },
        { ImGuiCol_FrameBg, c.back },
        { ImGuiCol_FrameBgHovered, raised },
        { ImGuiCol_FrameBgActive, lifted },
        { ImGuiCol_ScrollbarBg, Fade(c.back, 0.0f) },
        { ImGuiCol_ScrollbarGrab, c.line },
        { ImGuiCol_ScrollbarGrabHovered, Mix(c.line, c.accent, 0.4f) },
        { ImGuiCol_ScrollbarGrabActive, c.accent },
        { ImGuiCol_CheckMark, c.accent },
        { ImGuiCol_SliderGrab, c.accent },
        { ImGuiCol_SliderGrabActive, Mix(c.accent, c.text, 0.3f) },
        { ImGuiCol_Button, raised },
        { ImGuiCol_ButtonHovered, lifted },
        { ImGuiCol_ButtonActive, Mix(c.plate, c.accent, 0.5f) },
        { ImGuiCol_Header, lifted },
        { ImGuiCol_HeaderHovered, Mix(c.plate, c.accent, 0.4f) },
        { ImGuiCol_HeaderActive, Mix(c.plate, c.accent, 0.5f) },
        { ImGuiCol_Separator, c.line },
        { ImGuiCol_ResizeGrip, c.line },
        { ImGuiCol_ResizeGripHovered, c.accent },
        { ImGuiCol_ResizeGripActive, c.accent },
        { ImGuiCol_PlotLines, c.accent },
        { ImGuiCol_TableBorderLight, Fade(c.line, 0.6f) },
        { ImGuiCol_TableBorderStrong, c.line },
        { ImGuiCol_NavCursor, c.good },
    };
    lookColors = (int) std::size(colors);
    for (const auto& [slot, color] : colors)
        ImGui::PushStyleColor(slot, color);

    // Square, like a plate
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f * scale, 4.0f * scale));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * scale, 6.0f * scale));
}

void PopLook()
{
    ImGui::PopStyleVar(9);
    ImGui::PopStyleColor(lookColors);
}

// PIECES -----------------------------
struct Sized
{
    Sized(const Host& host, float times) : _on(host.sizedFonts)
    {
        if (_on)
            ImGui::PushFontSize(std::round(ImGui::GetFontSize() * times));
    }
    ~Sized()
    {
        if (_on)
            ImGui::PopFontSize();
    }

  private:
    bool _on;
};

static void Wrapped(const char* text, const ImVec4& color)
{
    if (text == nullptr || *text == 0)
        return;
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(text); // Never a format: names and help hold % signs
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

static void Dim(const char* text) { Wrapped(text, Colors().dim); }
static void Warn(const char* text) { Wrapped(text, Colors().accent); }

static const char* WhenText(When when)
{
    switch (when)
    {
    case When::Raid:
        return "Next raid";
    case When::Start:
        return "Next game start";
    default:
        return "";
    }
}

static void CardTitle(const Host& host, const char* title)
{
    ImGui::Spacing();
    if (title == nullptr || *title == 0)
        return;
    Sized size(host, 1.15f);
    ImGui::PushStyleColor(ImGuiCol_Text, Colors().accent);
    ImGui::TextUnformatted(title);
    ImGui::PopStyleColor();
}

static bool BeginRows(const Host& host, const char* id)
{
    if (!ImGui::BeginTable(id, 2, ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_NoSavedSettings))
        return false;
    ImGui::TableSetupColumn("what", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("set", ImGuiTableColumnFlags_WidthFixed, 330.0f * host.scale);
    return true;
}

// The words on the left; the caller draws the control in the next column
static void Words(const Host& host, const char* id, const char* label, const char* help, const char* when,
                  const char* why)
{
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);

    if (target == id && host.nowMs < targetUntil)
    {
        ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(Fade(Colors().accent, 0.25f)));
        if (scrollToTarget)
            ImGui::SetScrollHereY(0.4f);
        scrollToTarget = false;
    }

    ImGui::AlignTextToFramePadding();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(label);
    ImGui::PopTextWrapPos();
    if (when != nullptr && *when != 0)
    {
        ImGui::SameLine();
        if (ImGui::GetContentRegionAvail().x < ImGui::CalcTextSize(when).x)
            ImGui::NewLine();
        ImGui::PushStyleColor(ImGuiCol_Text, Colors().accent);
        ImGui::TextUnformatted(when);
        ImGui::PopStyleColor();
    }
    Dim(help);
    Warn(why);
    ImGui::TableSetColumnIndex(1);
}

// Choices side by side. Returns the one pressed, or -1.
static int Segments(const char* id, const std::vector<std::string>& labels, int chosen,
                    const std::vector<bool>& off = {})
{
    int pressed = -1;
    const float gap = 2.0f;
    const float width = (ImGui::GetContentRegionAvail().x - gap * (float) (labels.size() - 1)) / (float) labels.size();

    ImGui::PushID(id);
    for (int i = 0; i < (int) labels.size(); i++)
    {
        if (i > 0)
            ImGui::SameLine(0.0f, gap);
        const bool on = i == chosen;
        const bool disabled = i < (int) off.size() && off[i];
        if (on)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, Colors().accent);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Colors().accent);
            ImGui::PushStyleColor(ImGuiCol_Text, Colors().ink);
        }
        ImGui::BeginDisabled(disabled);
        ImGui::PushID(i);
        if (ImGui::Button(labels[i].c_str(), ImVec2(width, 0.0f)))
            pressed = i;
        ImGui::PopID();
        ImGui::EndDisabled();
        if (on)
            ImGui::PopStyleColor(3);
    }
    ImGui::PopID();
    return pressed;
}

static bool FitsSegments(const std::vector<std::string>& labels)
{
    if (labels.size() > 4)
        return false;
    const float each = ImGui::GetContentRegionAvail().x / (float) std::max<size_t>(labels.size(), 1);
    return std::all_of(
        labels.begin(), labels.end(), [each](const std::string& label)
        { return ImGui::CalcTextSize(label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f < each; });
}

static bool Switch(const char* id, bool& on)
{
    ImGui::PushID(id);
    const bool changed = ImGui::Checkbox(on ? "On" : "Off", &on);
    ImGui::PopID();
    return changed;
}

// ROWS OF OUR OWN FILES -----------------------------
static const Row* FindRow(const char* id)
{
    for (const auto& page : kPages)
        for (int c = 0; c < page.count; c++)
            for (int r = 0; r < page.cards[c].count; r++)
                if (strcmp(page.cards[c].rows[r].id, id) == 0)
                    return &page.cards[c].rows[r];
    return nullptr;
}

static bool Upscaling()
{
    const auto mode = store.Upscaler("mode", "off");
    return mode != "off" && mode != "watch";
}

static bool SizeOverridden()
{
    auto config = Config::Instance();
    return config->UpscaleRatioOverrideEnabled.value_or_default() ||
           config->QualityRatioOverrideEnabled.value_or_default();
}

// Where two settings meet: which one wins, and whether this one does nothing now
static const char* Meeting(const Row& row, bool& idle)
{
    const std::string id = row.id;
    if (id == "Features:TAAU" && Upscaling())
    {
        idle = true;
        return "Held on while an upscaler draws";
    }
    if (id == "Features:RENDER_SCALE" && Upscaling())
    {
        idle = true;
        return "No effect while an upscaler draws: Quality wins";
    }
    if ((id == "preset" || id == "scale") && SizeOverridden())
    {
        idle = true;
        return "The size fixed on OptiScaler's Size and scaling page wins";
    }
    if (id == "preset" && !store.Upscaler("scale", "").empty())
        return "Size of your own, below, wins";
    if (id == "Features:SHARPEN" && Upscaling() && Config::Instance()->OverrideSharpness.value_or_default() &&
        Config::Instance()->Sharpness.value_or_default() > 0.0f && store.Number(row) > 0.0f)
        return "Adds to Sharpness on the Picture page. Use one";
    if (id == "modbias" && Config::Instance()->MipmapBiasOverride.has_value() && store.Number(row) != 0.0f)
        return "OptiScaler's Mipmap Bias is set too. Use one";
    if (id == "modaniso" && Config::Instance()->AnisotropyOverride.has_value() && store.Number(row) > 0.0f)
        return "OptiScaler's Anisotropic Filtering is set too. Use one";
    if (id == "Features:UNLIMITED_FPS" && store.On(row) && Config::Instance()->FramerateLimit.value_or_default() > 0.0f)
        return "The FPS limit on OptiScaler's Frame rate page still holds";
    return nullptr;
}

static void Control(const Row& row, const Host& host)
{
    ImGui::SetNextItemWidth(-FLT_MIN);

    switch (row.type)
    {
    case 'c':
    {
        bool on = row.keep == Keep::None ? row.usual >= 0.5f : store.On(row);
        if (Switch("switch", on))
            store.SetNumber(row, on ? 1.0f : 0.0f);
        break;
    }
    case 's':
    {
        const bool dragged = draggedRow == row.id;
        float value = dragged ? draggedValue : store.Number(row);
        const bool zero = *row.zero != 0 && std::abs(value - row.zeroAt) < row.step * 0.5f;
        if (ImGui::SliderFloat("##value", &value, row.least, row.most, zero ? row.zero : row.format,
                               ImGuiSliderFlags_AlwaysClamp))
        {
            draggedRow = row.id;
            draggedValue = row.least + std::round((value - row.least) / row.step) * row.step;
        }
        // Written once it is let go, not on every frame of the pull
        if (ImGui::IsItemDeactivatedAfterEdit() && draggedRow == row.id)
        {
            store.SetNumber(row, draggedValue);
            draggedRow.clear();
        }
        break;
    }
    case 'o':
    {
        const auto labels = Split(row.options);
        const int chosen = store.Choice(row);
        if (FitsSegments(labels))
        {
            if (const int pressed = Segments("choice", labels, chosen); pressed >= 0)
                store.SetChoice(row, pressed);
        }
        else if (ImGui::BeginCombo("##choice",
                                   chosen >= 0 && chosen < (int) labels.size() ? labels[chosen].c_str() : ""))
        {
            for (int i = 0; i < (int) labels.size(); i++)
            {
                if (ImGui::Selectable(labels[i].c_str(), i == chosen))
                    store.SetChoice(row, i);
            }
            ImGui::EndCombo();
        }
        break;
    }
    case 'b':
        if (strcmp(row.id, "f9-again") == 0)
        {
            const bool failed = store.Exists(row.key);
            ImGui::BeginDisabled(!failed);
            if (ImGui::Button(failed ? "Try again" : "Nothing to try again", ImVec2(-FLT_MIN, 0.0f)))
                store.Remove(row.key);
            ImGui::EndDisabled();
        }
        else if (strcmp(row.id, "f9-dump") == 0)
        {
            if (ImGui::Button("Save it", ImVec2(-FLT_MIN, 0.0f)))
                store.Touch(row.key);
        }
        else
        {
            ImGui::Button("Not available yet", ImVec2(-FLT_MIN, 0.0f));
        }
        break;
    default:
        if (strcmp(row.id, "modenow") == 0)
            Dim(host.drawing ? host.upscalerName.c_str() : "The game's own, or nothing to upscale here");
        else if (row.keep == Keep::Bridge)
            Dim(store.LastLine(row.key).c_str());
        break;
    }
}

static void DrawRow(const Row& row, const Host& host)
{
    ImGui::PushID(row.id);

    bool idle = false;
    std::string why = row.blocked;
    if (why.empty() && *row.only != 0)
    {
        const std::string only = row.only;
        if (only == "dx11" && host.dx12)
            why = "Only under DirectX 11";
        else if (only == "nvidia" && !host.rtx)
            why = "Needs an NVIDIA RTX card";
        else if (only == "hull" && store.Choice(*FindRow("maplook")) != 0)
            why = "Needs Look: Hull plate";
    }
    if (why.empty() && *row.needs != 0)
    {
        if (const auto on = FindRow(row.needs); on != nullptr && !store.On(*on))
            why = std::string("Needs ") + on->label;
    }
    const bool off = !why.empty() || (!store.Found() && row.keep != Keep::None);
    if (why.empty())
    {
        if (const auto met = Meeting(row, idle))
            why = met;
    }

    Words(host, row.id, row.label, row.help, WhenText(row.when), why.c_str());

    const bool changed = store.Changed(row);
    if (changed)
    {
        if (ImGui::Button("Back"))
            store.Reset(row);
        ImGui::SetItemTooltip("Back to the usual");
        ImGui::SameLine();
    }
    ImGui::BeginDisabled(off || idle);
    Control(row, host);
    ImGui::EndDisabled();

    ImGui::PopID();
}

static void DrawCards(const Page& page, const Host& host)
{
    for (int c = 0; c < page.count; c++)
    {
        const auto& card = page.cards[c];
        CardTitle(host, card.title);
        ImGui::PushID(c);
        if (BeginRows(host, "rows"))
        {
            for (int r = 0; r < card.count; r++)
                DrawRow(card.rows[r], host);
            ImGui::EndTable();
        }
        ImGui::PopID();
    }
}

static int ChangedOn(const Page& page)
{
    int changed = 0;
    for (int c = 0; c < page.count; c++)
        for (int r = 0; r < page.cards[c].count; r++)
            changed += store.Changed(page.cards[c].rows[r]) ? 1 : 0;
    return changed;
}

// FRAME GENERATION -----------------------------
static bool StreamlineThere(double nowMs)
{
    static bool there = false;
    static double lookedAt = -1.0e9;
    if (nowMs - lookedAt > 2000.0)
    {
        lookedAt = nowMs;
        std::error_code error;
        const auto folder = std::filesystem::path(Config::Instance()->MainDllPath.value_or(L".")) / L"streamline";
        there = std::filesystem::exists(folder / L"sl.interposer.dll", error) &&
                std::filesystem::exists(folder / L"nvngx_dlssg.dll", error);
    }
    return there;
}

static bool FramesOn()
{
    auto config = Config::Instance();
    return config->FGEnabled.value_or_default() && config->FGInput.value_or_default() == FGInput::Upscaler &&
           config->FGOutput.value_or_default() != FGOutput::NoFG;
}

// XeFG makes no frames in exclusive full screen, so the game is held borderless while it is the one at work
static void HoldBorderless()
{
    static bool held = false;
    auto config = Config::Instance();
    const bool wanted = FramesOn() && config->FGOutput.value_or_default() == FGOutput::XeFG;
    if (wanted && !config->FGXeFGForceBorderless.value_or_default())
    {
        config->FGXeFGForceBorderless = true;
        unsaved = true;
    }
    else if (!wanted && held)
    {
        config->FGXeFGForceBorderless.reset();
    }
    held = wanted;
}

static void SetFrames(FGOutput output, const Host& host)
{
    auto config = Config::Instance();
    if (output == FGOutput::NoFG)
    {
        config->FGInput = FGInput::NoFG;
        config->FGEnabled = false;
    }
    else
    {
        config->FGInput = FGInput::Upscaler;
        config->FGOutput = output;
        config->FGEnabled = true;
        // NVIDIA's own runs on its cards only; elsewhere the replacement OptiScaler comes with makes the frames
        if (output == FGOutput::DLSSG)
            config->FGNvngxReplacement = host.rtx ? FGNvngxReplacement::None : FGNvngxReplacement::Nukems;
        // The HUD ghosts without it. Someone who turned it off keeps it off.
        if (!config->FGHUDFix.has_value())
            config->FGHUDFix = true;
    }
    HoldBorderless();
    unsaved = true;
}

static void FramesChoice(const Host& host)
{
    static const FGOutput outputs[] = { FGOutput::NoFG, FGOutput::FSRFG, FGOutput::XeFG, FGOutput::DLSSG };
    const auto now = Config::Instance()->FGOutput.value_or_default();
    int chosen = FramesOn() ? -1 : 0;
    for (int i = 1; i < 4 && chosen < 0; i++)
        chosen = outputs[i] == now ? i : chosen;

    const bool blocked = !host.dx12;
    const int pressed = Segments("frames", { "Off", "FSR", "XeFG", "DLSSG" }, chosen,
                                 { false, blocked, blocked, blocked || !StreamlineThere(host.nowMs) });
    if (pressed >= 0 && pressed != chosen)
        SetFrames(outputs[pressed], host);
}

static std::string FramesWhy(const Host& host)
{
    if (!host.dx12)
        return "Needs DirectX 12. Choose it on PvE, The game's picture";
    if (!Upscaling())
        return "Needs an upscaler: the frames are made from what it is given";

    auto& state = State::Instance();
    const bool wanted = FramesOn();
    const bool running = state.activeFgInput == FGInput::Upscaler && state.activeFgOutput != FGOutput::NoFG;
    if (wanted != running || (wanted && state.activeFgOutput != Config::Instance()->FGOutput.value_or_default()))
        return "Press Save Settings, then start the game again";
    return {};
}

static void DrawFrames(const Host& host)
{
    CardTitle(host, "Frame generation");
    if (BeginRows(host, "rows"))
    {
        ImGui::PushID("by");
        Words(
            host, "frames-by", "Made by",
            "Puts a made frame after each drawn one: smoother to look at, with a little more delay on mouse and keys. "
            "FSR and XeFG run on any card",
            WhenText(When::Start), FramesWhy(host).c_str());
        FramesChoice(host);
        if (!StreamlineThere(host.nowMs))
            Dim("DLSSG needs NVIDIA's files, from the launcher");
        else if (!host.rtx)
            Dim("On this card DLSSG makes its frames with FSR");
        if (FramesOn() && Config::Instance()->FGOutput.value_or_default() == FGOutput::XeFG)
            Dim("XeFG makes no frames in full screen, so the game is held borderless");
        ImGui::PopID();

        ImGui::PushID("hud");
        Words(host, "frames-hud", "Keep the HUD steady",
              "Without it the HUD ghosts as you turn. OptiScaler calls it HUDFix", "", "");
        bool steady = Config::Instance()->FGHUDFix.value_or_default();
        ImGui::BeginDisabled(!host.dx12);
        if (Switch("steady", steady))
        {
            Config::Instance()->FGHUDFix = steady;
            unsaved = true;
        }
        ImGui::EndDisabled();
        ImGui::PopID();
        ImGui::EndTable();
    }

    CardTitle(host, "What the frames are made from");
    if (BeginRows(host, "inputs"))
    {
        struct Input
        {
            const char* id;
            const char* name;
            const char* about;
            bool ready;
        };
        static const Input inputs[] = {
            { "in-upscaler", "What the upscaler is given",
              "OptiFG. Seen working in raids with FSR and XeFG, each with DLSS, FSR and XeSS input", true },
            { "in-fsrfg", "FSR frame generation input",
              "Our mod would hand over a picture without the HUD, so the HUD needs no fixing", false },
            { "in-dlssg", "DLSSG input", "The same through NVIDIA's Streamline", false },
        };
        for (const auto& input : inputs)
        {
            ImGui::PushID(input.id);
            Words(host, input.id, input.name, input.about, "", input.ready ? "" : "Not built yet");
            ImGui::BeginDisabled(!input.ready);
            if (input.ready)
                Wrapped(FramesOn() ? "In use" : "Used when frame generation is on", Colors().good);
            else
                ImGui::Button("Not available yet", ImVec2(-FLT_MIN, 0.0f));
            ImGui::EndDisabled();
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    Dim("Every other frame generation setting is under OptiScaler, Frame generation.");
}

// PRESETS -----------------------------
static void DrawPresets(const Host& host)
{
    static int asked = -1; // The one waiting for a yes, 100 for start over
    CardTitle(host, "Difficulty");
    Dim("Sets how everyone fights. What you changed on the other pages goes back to the usual first; switches such as "
        "the "
        "map and hints stay. Counts from the next game start.");
    ImGui::BeginDisabled(!store.Found());
    for (int i = 0; i < (int) std::size(kDifficulties); i++)
    {
        if (i > 0)
            ImGui::SameLine();
        if (ImGui::Button(kDifficulties[i].name))
            asked = i;
    }
    CardTitle(host, "Start over");
    if (ImGui::Button("Put every PvE setting back"))
        asked = 100;
    ImGui::EndDisabled();

    if (asked >= 0)
    {
        ImGui::Spacing();
        Warn(asked == 100 ? "Put every PvE setting back to the usual, switches too?"
                          : (std::string("Use ") + kDifficulties[asked].name + " and drop your own changes?").c_str());
        if (ImGui::Button("Yes"))
        {
            asked == 100 ? store.ResetAll() : store.ApplyDifficulty(kDifficulties[asked]);
            asked = -1;
        }
        ImGui::SameLine();
        if (ImGui::Button("No"))
            asked = -1;
    }

    CardTitle(host, "Your own presets");
    Dim("Save and load them in the launcher, on the Bots page, for now.");
}

// PICTURE -----------------------------
static void DrawPicture(Host& host)
{
    auto config = Config::Instance();
    const auto display = ImGui::GetIO().DisplaySize;

    if (!store.Found())
        Warn("Our mod's folder was not found, so Quality can't be changed here. Start the game from the launcher.");

    CardTitle(host, "Quality");
    Dim("How large the game draws before the picture is enlarged. Smaller is faster.");

    struct Quality
    {
        const char* name;
        const char* value;
        float ratio;
    };
    static const Quality qualities[] = { { "Native AA", "native", 1.0f },
                                         { "Quality", "quality", 1.5f },
                                         { "Balanced", "balanced", 1.7f },
                                         { "Performance", "performance", 2.0f } };
    const auto preset = store.Upscaler("preset", "quality");
    const auto own = store.Upscaler("scale", "");
    const bool overridden = SizeOverridden();
    const bool custom = customSize || overridden || !own.empty();

    std::vector<std::string> labels;
    int chosen = custom ? 4 : -1;
    for (int i = 0; i < 4; i++)
    {
        char text[64];
        snprintf(text, sizeof(text), "%s\n%.0fx%.0f", qualities[i].name, display.x / qualities[i].ratio,
                 display.y / qualities[i].ratio);
        labels.push_back(text);
        if (!custom && Upscaling() && preset == qualities[i].value)
            chosen = i;
    }
    labels.push_back("Custom\nAny size");

    ImGui::BeginDisabled(!store.Found());
    const int pressed = Segments("quality", labels, chosen);
    ImGui::EndDisabled();
    if (pressed >= 0 && pressed < 4)
    {
        customSize = false;
        std::vector<std::pair<std::string, std::string>> values { { "preset", qualities[pressed].value },
                                                                  { "scale", "" } };
        if (!Upscaling())
            values.push_back({ "mode", "dlss" });
        store.SetUpscaler(values);
        // A size fixed in OptiScaler would win over the one just picked
        if (overridden)
        {
            config->UpscaleRatioOverrideEnabled = false;
            config->QualityRatioOverrideEnabled = false;
            unsaved = true;
        }
    }
    else if (pressed == 4)
    {
        customSize = true;
        if (!overridden)
        {
            float ratio = 1.5f;
            for (const auto& quality : qualities)
                ratio = preset == quality.value ? quality.ratio : ratio;
            if (!own.empty())
                ratio = 100.0f / std::clamp((float) atof(own.c_str()), 50.0f, 100.0f);
            config->UpscaleRatioOverrideValue = ratio;
            config->UpscaleRatioOverrideEnabled = true;
            unsaved = true;
        }
    }
    if (config->UpscaleRatioOverrideEnabled.value_or_default())
    {
        float ratio = config->UpscaleRatioOverrideValue.value_or_default();
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::SliderFloat("##ratio", &ratio, 1.0f, 2.0f, "Shrink by %.2fx", ImGuiSliderFlags_AlwaysClamp))
        {
            config->UpscaleRatioOverrideValue = ratio;
            unsaved = true;
        }
    }

    ImGui::Spacing();
    if (!BeginRows(host, "picture"))
        return;

    ImGui::PushID("upscaler");
    static std::string refused;
    const bool throughOpti = store.Upscaler("mode", "off") == "dlss";
    Words(host, "p-upscaler", "Upscaler", "What does the enlarging. DLSS needs an RTX card", "",
          !refused.empty() ? refused.c_str()
          : !Upscaling()   ? "Off now. Pick one to turn upscaling on"
          : !throughOpti   ? "One built into our mod draws now. Pick one to hand it to OptiScaler"
                           : "");
    if (const int pick = Segments("pick", { "FSR 3.1", "FSR 4", "XeSS", "DLSS" },
                                  throughOpti && host.picked != Pick::Other ? (int) host.picked : -1,
                                  { false, false, false, !host.rtx });
        pick >= 0)
    {
        if (host.pick((Pick) pick))
        {
            refused.clear();
            store.SetUpscaler({ { "mode", "dlss" } }); // Our mod hands the picture to OptiScaler
            unsaved = true;
        }
        else
        {
            refused = "This PC can't run that one";
        }
    }
    ImGui::PopID();

    ImGui::PushID("sharpness");
    Words(host, "p-sharpness", "Sharpness", "0 is none", "", "");
    float sharpness =
        config->OverrideSharpness.value_or_default() ? config->Sharpness.value_or_default() * 100.0f : 0.0f;
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::SliderFloat("##sharpness", &sharpness, 0.0f, 100.0f, "%.0f%%", ImGuiSliderFlags_AlwaysClamp))
    {
        config->OverrideSharpness = true;
        config->Sharpness = std::round(sharpness) / 100.0f;
        unsaved = true;
    }
    ImGui::PopID();

    ImGui::PushID("edges");
    const float bias = config->MipmapBiasOverride.value_or(0.0f);
    const int filter = config->AnisotropyOverride.value_or(0);
    const bool calm =
        std::abs(bias - 0.5f) < 0.001f && filter == 16 && config->MipmapBiasOverrideAll.value_or_default();
    const bool plain = !config->MipmapBiasOverride.has_value() && !config->AnisotropyOverride.has_value();
    Words(host, "p-edges", "Stairs and thin edges",
          calm || plain ? "Calmer shimmers less, with slightly softer textures"
                        : "Now something of your own, from OptiScaler's Textures page",
          "Next start, or a new size", "");
    if (const int edges = Segments("edges", { "The game's", "Calmer" }, plain ? 0 : calm ? 1 : -1); edges >= 0)
    {
        host.setEdges(edges == 1);
        unsaved = true;
    }
    ImGui::PopID();

    ImGui::PushID("frames");
    Words(host, "p-frames", "Frame generation", "More on PvE, Frame generation", WhenText(When::Start),
          FramesWhy(host).c_str());
    FramesChoice(host);
    ImGui::PopID();

    if (const auto limit = FindRow("Features:UNLIMITED_FPS"))
        DrawRow(*limit, host);

    ImGui::PushID("fps");
    Words(host, "p-fps", "Frame rate display", "", "", "");
    static const FpsOverlay types[] = { FpsOverlay_JustFPS, FpsOverlay_Detailed, FpsOverlay_FullGraph };
    int shown = config->ShowFps.value_or_default() ? -1 : 0;
    for (int i = 0; i < 3 && shown < 0; i++)
        shown = config->FpsOverlayType.value_or_default() == types[i] ? i + 1 : shown;
    if (const int type = Segments("type", { "Off", "FPS", "Detailed", "Graphs" }, shown); type >= 0)
    {
        config->ShowFps = type > 0;
        if (type > 0)
            config->FpsOverlayType = types[type - 1];
        unsaved = true;
    }
    ImGui::PopID();

    ImGui::PushID("latency");
    Words(host, "p-latency", "Low latency", "Less delay between your mouse and the screen", "", "");
    if (ImGui::Button("Open its page", ImVec2(-FLT_MIN, 0.0f)))
        OpenPage("latency");
    ImGui::PopID();

    ImGui::PushID("key");
    Words(host, "p-key", "Menu key", "Opens and closes this menu", "", "");
    if (ImGui::Button((host.menuKey + ", change it").c_str(), ImVec2(-FLT_MIN, 0.0f)))
        OpenPage("menu");
    ImGui::PopID();

    ImGui::EndTable();
}

// CREDITS -----------------------------
static void DrawCredits(const Host& host)
{
    CardTitle(host, "OptiScaler");
    Dim("This menu is a changed version of OptiScaler, made for Marauders PvE. Changed from 2026-12-29 on. OptiScaler "
        "does "
        "the upscaling and frame generation; the Picture, PvE and Debug pages and this window's look were added.");
    ImGui::Spacing();
    Dim("OptiScaler is by cdozdil, FakeMichau and everyone who has worked on it: github.com/optiscaler/OptiScaler");

    CardTitle(host, "Licence");
    Dim("OptiScaler and this changed version are free software under the GNU General Public License, version 3. You "
        "may "
        "share and change them under its terms. They come with ABSOLUTELY NO WARRANTY, as far as the law allows.");
    ImGui::Spacing();
    Dim("Source code and the full licence text: github.com/Zeroradiance/marauders-pve-settings (file LICENSE), or "
        "www.gnu.org/licenses/gpl-3.0.html");

    CardTitle(host, "Thanks, from OptiScaler");
    Dim("PotatoOfDoom for CyberFSR2. Artur for DLSS Enabler and help with NVNGX. LukeFZ and Nukem for their mods and "
        "knowledge. FakeMichau, QM and TheRazerMD for support and testing. Cryio, krispy, krisshietala, Lordubuntu, "
        "scz "
        "and Veeqo for the compatibility matrix. The whole DLSS2FSR community.");

    CardTitle(host, "Parts by others");
    Dim("AMD FidelityFX SDK. Intel XeSS. Dear ImGui. FreeType, under the FreeType License. Microsoft Detours and the "
        "DirectX Agility SDK. spdlog, simpleini, magic_enum, unordered_dense, nlohmann json, Vulkan headers. NVIDIA "
        "NVAPI "
        "headers. Their licences are in the source and in the Licenses folder of each build.");
}

// FINDING A SETTING -----------------------------
struct Entry
{
    std::string label;
    std::string where;
    std::string words; // Small letters
    int tab;
    std::string page;
    std::string row;
};

static std::string Small(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return (char) std::tolower(c); });
    return text;
}

static const std::vector<Entry>& Index(const Host& host)
{
    static std::vector<Entry> all;
    if (!all.empty())
        return all;

    auto add =
        [&](const char* label, std::string where, const std::string& more, int to, const char* page, const char* row)
    { all.push_back({ label, where, Small(std::string(label) + " " + where + " " + more), to, page, row }); };

    add("Quality", "Picture", "preset size native performance balanced dlaa custom", TabPicture, "", "");
    add("Upscaler", "Picture", "fsr xess dlss", TabPicture, "", "p-upscaler");
    add("Sharpness", "Picture", "", TabPicture, "", "p-sharpness");
    add("Stairs and thin edges", "Picture", "calmer shimmer textures mipmap", TabPicture, "", "p-edges");
    add("Frame rate display", "Picture", "fps counter overlay", TabPicture, "", "p-fps");
    add("Low latency", "Picture", "reflex lag anti-lag", TabPicture, "", "p-latency");
    add("Menu key", "Picture", "home insert", TabPicture, "", "p-key");
    add("Frame generation", "PvE, Frame generation", "fsr-fg xefg dlssg optifg made by", TabPve, FramesPage,
        "frames-by");
    add("Keep the HUD steady", "PvE, Frame generation", "hudfix ghosting", TabPve, FramesPage, "frames-hud");
    add("FSR frame generation input", "PvE, Frame generation", "", TabPve, FramesPage, "in-fsrfg");
    add("DLSSG input", "PvE, Frame generation", "streamline", TabPve, FramesPage, "in-dlssg");
    add("Difficulty presets", "PvE, Presets", "easy normal hard reset", TabPve, PresetsPage, "");
    add("Credits and licence", "Credits", "gpl optiscaler source thanks", TabCredits, "", "");

    for (const auto& page : kPages)
    {
        const bool debug = strcmp(page.id, DebugPage) == 0;
        for (int c = 0; c < page.count; c++)
        {
            for (int r = 0; r < page.cards[c].count; r++)
            {
                const auto& row = page.cards[c].rows[r];
                std::string where = debug ? "Debug" : std::string("PvE, ") + page.name;
                if (*page.cards[c].title != 0)
                    where += std::string(", ") + page.cards[c].title;
                add(row.label, where, std::string(row.help) + " " + row.key + " " + row.options,
                    debug ? TabDebug : TabPve, page.id, row.id);
            }
        }
    }

    for (const auto& found : kOptiScaler)
    {
        std::string name = found.page;
        for (const auto& page : host.pages)
            name = page.id == found.page ? page.name : name;
        add(found.label, "OptiScaler, " + name + ", " + found.card, found.more, TabOptiScaler, found.page, "");
    }
    return all;
}

static void Go(const Entry& entry, const Host& host)
{
    tab = entry.tab;
    if (entry.tab == TabPve)
        pvePage = entry.page;
    else if (entry.tab == TabOptiScaler)
        optiPage = entry.page;
    target = entry.row;
    targetUntil = host.nowMs + 4000.0;
    scrollToTarget = true;
    query[0] = 0;
}

static std::vector<const Entry*> Search(const Host& host)
{
    std::vector<std::string> wanted;
    std::stringstream in(Small(query));
    for (std::string word; in >> word;)
        wanted.push_back(word);

    std::vector<std::pair<int, const Entry*>> hits;
    for (const auto& entry : Index(host))
    {
        const auto label = Small(entry.label);
        auto in_ = [&](const std::string& text)
        {
            return std::all_of(wanted.begin(), wanted.end(),
                               [&](const std::string& word) { return text.find(word) != std::string::npos; });
        };
        if (!in_(entry.words))
            continue;
        const int score = label == Small(query) ? 0 : in_(label) ? (label.starts_with(wanted[0]) ? 1 : 2) : 3;
        hits.push_back({ score, &entry });
    }
    std::stable_sort(hits.begin(), hits.end(), [](const auto& a, const auto& b) { return a.first < b.first; });

    std::vector<const Entry*> out;
    for (const auto& hit : hits)
        out.push_back(hit.second);
    return out;
}

static void DrawResults(const Host& host, bool enter)
{
    const auto hits = Search(host);
    if (hits.empty())
    {
        Dim("Nothing by that name");
        return;
    }
    if (enter)
    {
        Go(*hits[0], host);
        return;
    }

    char text[48];
    snprintf(text, sizeof(text), "%zu found", hits.size());
    Dim(text);
    if (!ImGui::BeginTable("results", 2, ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_NoSavedSettings))
        return;
    for (size_t i = 0; i < std::min<size_t>(hits.size(), 60); i++)
    {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::PushID((int) i);
        if (ImGui::Selectable(hits[i]->label.c_str(), false, ImGuiSelectableFlags_SpanAllColumns))
            Go(*hits[i], host);
        ImGui::PopID();
        ImGui::TableSetColumnIndex(1);
        Dim(hits[i]->where.c_str());
    }
    ImGui::EndTable();
    if (hits.size() > 60)
        Dim("Type more to narrow it down.");
}

// THE WINDOW -----------------------------
struct RailItem
{
    std::string id;
    std::string name;
    std::string group;
    int changed = 0;
};

static void DrawRail(const Host& host, const std::vector<RailItem>& items, std::string& chosen)
{
    ImGui::BeginChild("rail", ImVec2(190.0f * host.scale, 0.0f), ImGuiChildFlags_NavFlattened);
    std::string group;
    for (const auto& item : items)
    {
        if (item.group != group)
        {
            group = item.group;
            ImGui::Spacing();
            Dim(group.c_str());
        }
        ImGui::PushID(item.id.c_str());
        if (ImGui::Selectable("##page", item.id == chosen, 0, ImVec2(0.0f, ImGui::GetFrameHeight())))
            chosen = item.id;
        const auto from = ImGui::GetItemRectMin();
        const auto to = ImGui::GetItemRectMax();
        const float y = from.y + (to.y - from.y - ImGui::GetTextLineHeight()) * 0.5f;
        auto draw = ImGui::GetWindowDrawList();
        draw->AddText(ImVec2(from.x + 8.0f * host.scale, y), ImGui::GetColorU32(ImGuiCol_Text), item.name.c_str());
        if (item.changed > 0)
        {
            const auto number = std::to_string(item.changed);
            draw->AddText(ImVec2(to.x - ImGui::CalcTextSize(number.c_str()).x - 4.0f * host.scale, y),
                          ImGui::GetColorU32(Colors().accent), number.c_str());
        }
        ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::SameLine();
}

static void DrawPve(const Host& host)
{
    std::vector<RailItem> items { { FramesPage, "Frame generation", "Picture" } };
    for (const auto& page : kPages)
    {
        if (strcmp(page.id, DebugPage) != 0)
            items.push_back({ page.id, page.name, page.group, ChangedOn(page) });
    }
    items.push_back({ PresetsPage, "Presets", "Presets" });
    DrawRail(host, items, pvePage);

    ImGui::PushID(pvePage.c_str());
    ImGui::BeginChild("page", ImVec2(0.0f, 0.0f), ImGuiChildFlags_NavFlattened);
    if (!store.Found())
        Warn("Our mod's folder was not found, so nothing here can be changed. Start the game from the launcher.");
    if (pvePage == FramesPage)
    {
        DrawFrames(host);
    }
    else if (pvePage == PresetsPage)
    {
        DrawPresets(host);
    }
    else
    {
        for (const auto& page : kPages)
        {
            if (pvePage != page.id)
                continue;
            Dim(page.thisPc ? "Only on this PC." : "How the raid plays for everyone in it: the host's settings count.");
            DrawCards(page, host);
        }
    }
    ImGui::EndChild();
    ImGui::PopID();
}

static void DrawOptiScaler(Host& host)
{
    std::vector<RailItem> items;
    for (const auto& page : host.pages)
        items.push_back({ page.id, page.name, page.group });
    DrawRail(host, items, optiPage);

    ImGui::PushID(optiPage.c_str());
    ImGui::BeginChild("page", ImVec2(0.0f, 0.0f), ImGuiChildFlags_NavFlattened);
    host.drawPage(optiPage);
    // Its own controls don't say when they change something
    if (GImGui->ActiveIdHasBeenEditedThisFrame && ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows))
        unsaved = true;
    ImGui::EndChild();
    ImGui::PopID();
}

static void DrawDebug(const Host& host)
{
    const auto menu = FindRow("Features:DEBUG_MENU");
    if (menu != nullptr && store.Found() && !store.On(*menu))
    {
        Dim("The debug menu is off.");
        if (ImGui::Button("Turn it on"))
            store.SetNumber(*menu, 1.0f);
        return;
    }

    Dim("For testing. In a raid with others only the host should use these.");
    CardTitle(host, "The upscaler's view");
    if (BeginRows(host, "view"))
    {
        ImGui::PushID("view");
        Words(host, "d-view", "Upscaler debug view", "FSR's working pictures over the game, for finding faults",
              "Next start", "");
        bool view = Config::Instance()->FsrDebugView.value_or_default();
        if (Switch("view", view))
        {
            Config::Instance()->FsrDebugView = view;
            unsaved = true;
        }
        ImGui::PopID();
        ImGui::EndTable();
    }
    for (const auto& page : kPages)
    {
        if (strcmp(page.id, DebugPage) == 0)
            DrawCards(page, host);
    }
}

static bool DrawTop(const Host& host)
{
    {
        Sized size(host, 1.5f);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("MARAUDERS");
    }
    ImGui::SameLine(0.0f, 18.0f * host.scale);

    for (int i = 0; i < TabCount; i++)
    {
        const bool on = tab == i && query[0] == 0;
        ImGui::PushStyleColor(ImGuiCol_Button, on ? Colors().accent : ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, on ? Colors().ink : Colors().text);
        if (ImGui::Button(kTabs[i]))
        {
            tab = i;
            query[0] = 0;
        }
        ImGui::PopStyleColor(2);
        ImGui::SameLine(0.0f, 4.0f * host.scale);
    }

    ImGui::SetNextItemWidth(std::max(120.0f * host.scale, ImGui::GetContentRegionAvail().x));
    const bool enter =
        ImGui::InputTextWithHint("##find", "Find a setting", query, sizeof(query),
                                 ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_EscapeClearsAll);
    ImGui::Separator();
    return enter;
}

static void DrawFoot(Host& host)
{
    ImGui::Separator();
    char text[256];
    snprintf(text, sizeof(text), "%s   %s   %.1f ms, %.0f fps%s%s",
             host.drawing ? host.upscalerName.c_str() : "No upscaler", host.sizes.c_str(), host.frameMs, host.fps,
             host.upscalerTime.empty() ? "" : "   Upscaler ", host.upscalerTime.c_str());
    Dim(text);

    ImGui::AlignTextToFramePadding();
    if (!store.Trouble().empty())
        ImGui::TextColored(Colors().accent, "%s", store.Trouble().c_str());
    else if (unsaved)
        ImGui::TextColored(Colors().accent, "Not saved yet: Save Settings keeps it for the next start");
    else
        ImGui::TextDisabled("PvE settings save themselves");

    const float padding = ImGui::GetStyle().FramePadding.x * 2.0f;
    const float gap = ImGui::GetStyle().ItemSpacing.x;
    const float width = ImGui::CalcTextSize("Open Wiki").x + ImGui::CalcTextSize("Save Settings").x +
                        ImGui::CalcTextSize("Close").x + padding * 3.0f + gap * 2.0f;
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, ImGui::GetContentRegionAvail().x - width));
    if (ImGui::Button("Open Wiki"))
        host.wiki();
    ImGui::SetItemTooltip("OptiScaler's wiki");
    ImGui::SameLine();
    if (ImGui::Button("Save Settings"))
    {
        host.save();
        unsaved = false;
    }
    ImGui::SameLine();
    if (ImGui::Button("Close"))
        host.close();
}

void OpenPage(const char* page)
{
    tab = TabOptiScaler;
    optiPage = page;
}

void Draw(Host& host)
{
    // OptiScaler's own list can change it too
    HoldBorderless();

    const bool enter = DrawTop(host);

    const float foot = ImGui::GetTextLineHeightWithSpacing() + ImGui::GetFrameHeightWithSpacing() +
                       ImGui::GetStyle().ItemSpacing.y * 2.0f;
    ImGui::BeginChild("middle", ImVec2(0.0f, -foot), ImGuiChildFlags_NavFlattened,
                      tab == TabPve || tab == TabOptiScaler ? ImGuiWindowFlags_NoScrollbar : 0);
    if (query[0] != 0 && Small(query).find_first_not_of(' ') != std::string::npos)
    {
        ImGui::BeginChild("found", ImVec2(0.0f, 0.0f));
        DrawResults(host, enter);
        ImGui::EndChild();
    }
    else
    {
        ImGui::PushID(tab);
        switch (tab)
        {
        case TabPicture:
            DrawPicture(host);
            break;
        case TabPve:
            DrawPve(host);
            break;
        case TabOptiScaler:
            DrawOptiScaler(host);
            break;
        case TabDebug:
            DrawDebug(host);
            break;
        default:
            DrawCredits(host);
            break;
        }
        ImGui::PopID();
    }
    ImGui::EndChild();

    DrawFoot(host);
}
} // namespace Marauders
