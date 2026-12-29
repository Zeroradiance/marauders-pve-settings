// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#pragma once

#include <functional>
#include <string>
#include <vector>

namespace Marauders
{
// What the launcher and this menu call the four upscalers
enum class Pick
{
    Fsr3,
    Fsr4,
    XeSS,
    DLSS,
    Other,
};

struct HostPage
{
    std::string id;
    std::string name;
    std::string group;
};

// What the menu asks of OptiScaler. Filled in by MenuCommon, so OptiScaler's own code stays where it is.
struct Host
{
    float scale = 1.0f;
    bool sizedFonts = false; // The font can be drawn at any size
    bool dx12 = false;
    bool rtx = false;
    bool drawing = false; // An upscaler is at work now
    std::string upscalerName;
    std::string sizes;
    std::string upscalerTime;
    double nowMs = 0.0;
    double frameMs = 0.0;
    double fps = 0.0;
    Pick picked = Pick::Other;
    std::string menuKey;

    std::vector<HostPage> pages;
    std::function<void(const std::string& page)> drawPage;
    std::function<bool(Pick)> pick; // False when this PC can't
    std::function<void(bool calm)> setEdges;
    std::function<void()> save;
    std::function<void()> close;
    std::function<void()> wiki;
};

// The menu's colours, over the whole window. Every PushLook needs its PopLook.
void PushLook(double nowMs, float scale);
void PopLook();

// Everything inside the window
void Draw(Host& host);

// Opens one of OptiScaler's pages
void OpenPage(const char* page);
} // namespace Marauders
