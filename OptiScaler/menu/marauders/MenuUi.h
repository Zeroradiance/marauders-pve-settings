// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
//
// The design's parts: boxes, lines, small polygons and text. Sizes are pixels of the design (drawn at 2560x1440),
// u() turns them into pixels of this screen.
#pragma once

#include <imgui/imgui.h>

namespace Marauders::Ui
{
// Hull plate, field chart and helm scope, as the map has them
struct Palette
{
    ImU32 back;   // Inside of a control
    ImU32 hull;   // The window
    ImU32 line;   // Lines and edges of controls
    ImU32 bone;   // Text
    ImU32 dim;    // Less important text
    ImU32 flare;  // What is chosen, and every warning
    ImU32 patina; // What works, and the pad's frame
    ImU32 on;     // The row that is pointed at
    ImU32 ink;    // Text on flare
    ImU32 top1;
    ImU32 top2;
    ImU32 gap; // Between the slants of the stripe
    ImU32 rail;
    ImU32 edge;
    ImU32 off;
    ImU32 offMain;
    ImU32 offBack;
};

enum class Weight
{
    Regular,
    SemiBold,
    ExtraBold,
};

void SetLook(int look);
const Palette& Colors();
void SetScale(float scale);
float Scale();
float u(float pixels); // Whole pixels of this screen
ImU32 Fade(ImU32 color, float alpha);

void LoadFonts();
void ForgetFonts(); // Their context is gone
ImFont* Font(Weight weight);
float FontPx(float size); // The ImGui size of a CSS size

ImVec2 Measure(const char* text, float size, Weight weight = Weight::Regular, float wrap = 0.0f);
// Draws and returns the size taken. With wrap the text breaks at that width.
ImVec2 Text(ImDrawList* draw, ImVec2 at, ImU32 color, const char* text, float size, Weight weight = Weight::Regular,
            float wrap = 0.0f);
void TextCentred(ImDrawList* draw, ImVec2 from, ImVec2 to, ImU32 color, const char* text, float size,
                 Weight weight = Weight::Regular);
void TextRight(ImDrawList* draw, ImVec2 from, ImVec2 to, ImU32 color, const char* text, float size,
               Weight weight = Weight::Regular);
// One line, cut short with three dots where it does not fit
void TextCut(ImDrawList* draw, ImVec2 at, float width, ImU32 color, const char* text, float size,
             Weight weight = Weight::Regular);

struct Hit
{
    bool pressed;
    bool hovered;
    bool focused; // By the pad or the keys
    bool held;
};

// A place that can be pressed, reached by mouse and pad
Hit Area(const char* id, ImVec2 at, ImVec2 size, bool disabled = false);

void Box(ImDrawList* draw, ImVec2 at, ImVec2 size, ImU32 fill, ImU32 border = 0);

// Choices side by side. Returns the one pressed, or -1.
int Segments(const char* id, ImVec2 at, float width, float height, const char* const* labels, int count, int chosen,
             unsigned offMask, float size, bool allOff = false, float gap = 4.0f, bool* hovered = nullptr);
// Two lines in each
int Tiles(const char* id, ImVec2 at, float width, const char* const* labels, const char* const* subs, int count,
          int chosen, bool allOff, bool* hovered = nullptr);
bool Switch(const char* id, ImVec2 at, bool on, bool disabled, bool* hovered = nullptr);
bool CheckBox(const char* id, ImVec2 at, bool on, bool disabled, bool round = false, bool* hovered = nullptr);
bool Button(const char* id, ImVec2 at, ImVec2 size, const char* label, float textSize, bool disabled = false,
            bool* hovered = nullptr);
// The button with two cut corners
bool CutButton(const char* id, ImVec2 at, ImVec2 size, const char* label, float textSize, bool filled,
               bool* hovered = nullptr);

// A bar. True while it is being moved; letGo once it was moved and is let go.
bool Bar(const char* id, ImVec2 at, ImVec2 size, float& value, float least, float most, float step, bool disabled,
         bool& letGo, bool* hovered = nullptr);
// A bar with two handles that stop at each other
bool RangeBar(const char* id, ImVec2 at, ImVec2 size, float& low, float& high, float least, float most, float step,
              bool disabled, bool& letGo, bool* hovered = nullptr);
// Arrows with a value between. -1, 1, or 0 when neither was pressed.
int Stepper(const char* id, ImVec2 at, ImVec2 size, const char* value, bool disabled, bool* hovered = nullptr);

// A tag like "Next start". Returns its width.
float Tag(ImDrawList* draw, ImVec2 at, const char* text);
float TagWidth(const char* text);
} // namespace Marauders::Ui
