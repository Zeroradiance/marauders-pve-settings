// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#pragma once

#include <functional>
#include <string>
#include <vector>

struct ImVec2;

namespace Marauders
{
// The upscalers the menu offers
enum class Pick
{
    Fsr3,
    Fsr4,
    XeSS,
    DLSS,
    Fsr2,
    Other,
};

// A setting or line that is no plain value of OptiScaler's file
struct Live
{
    double value = 0.0;               // A switch, a number, the place in a list, 0xRRGGBB. Not a number: none set
    std::string text;                 // What a text box or a shown line holds
    std::vector<std::string> options; // Of a list, empty: the item's own. Of a table, its lines
    std::vector<unsigned> swatches;   // Ready colours, 0xRRGGBB
    const char* note = nullptr;       // Why it does nothing now
    bool usable = true;
};

// What the menu asks of OptiScaler. Filled in by MenuCommon, so OptiScaler's own code stays where it is.
struct Host
{
    float userScale = 0.0f; // OptiScaler's Menu Scale, 0 = automatic
    bool dx12 = false;
    bool rtx = false;
    bool intel = false;
    bool drawing = false; // An upscaler is at work now
    const char* upscalerName = "";
    const char* drawsAt = "";   // The size the game draws
    const char* shownAt = "";   // Draws at -> shown at
    const char* fsr4Model = ""; // The FSR 4 network FFX runs, empty while that is not known
    int fsr4Preset = -1;        // The FSR 4 preset in use, -1 while that is not known
    float upscalerMs = -1.0f;
    double nowMs = 0.0;
    double frameMs = 0.0;
    double fps = 0.0;
    float frames[46] {}; // The last frame times, newest last
    Pick picked = Pick::Other;
    int fgRunning = 0;       // The output making frames now, 0 = none
    bool dlssgFiles = false; // NVIDIA's frame generation files are there
    const std::vector<const char*>* ffxVersions = nullptr;

    std::function<bool(Pick)> pick; // False when this PC can't
    std::function<void(bool calm)> setEdges;
    std::function<void()> save;
    std::function<void()> close;
    std::function<void()> wiki;
    std::function<void()> reinit;    // Makes the upscaler anew
    std::function<void()> fgChanged; // Frame generation takes a new setting
    std::function<std::string(int)> keyName;
    // By the id of an item. False for one OptiScaler has nothing behind.
    std::function<bool(const std::string& id, Live& live)> read;
    std::function<void(const std::string& id, double value)> write; // 1 for a button
    std::function<void(const std::string& id, const std::string& text)> writeText;
    std::function<void(bool)> captureKey; // Starts or ends waiting for a key
    std::function<int()> capturedKey;     // 0 while none was pressed
    // The Status page, by the label of a line: a text, or for a lamp "1" lit, "w" lit as a warning, "0" dark.
    // False for a label it does not know.
    std::function<bool(const std::string& label, std::string& value)> status;
};

// Loads the menu's own font. Between frames or before the first window of one.
void LoadFonts();
// The ImGui context that held them is gone
void ForgetFonts();

// Width and height of the window on a screen of this size
ImVec2 WindowSize(const ImVec2& screen, float userScale);

// The menu's colours, over the whole window. Every PushLook needs its PopLook.
void PushLook(double nowMs, float userScale);
void PopLook();

// Everything inside the window
void Draw(Host& host);

// The menu is not on screen: whatever waits to be saved is saved now
void Closed(const std::function<void()>& save);

// Opens the page that stands for one of OptiScaler's tabs
void OpenPage(const char* tab, const char* page);
// F9 was pressed: goes to the Debug tab. True when the menu has to open or close for it
bool DebugKey(bool open);
} // namespace Marauders
