// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#include "pch.h"
#include "MenuUi.h"
#include "MenuFonts.h"

#include <imgui/imgui_internal.h>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace Marauders::Ui
{
static constexpr ImU32 Rgb(unsigned rgb) { return IM_COL32((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF, 255); }

static constexpr Palette kPalettes[] = {
    { Rgb(0x110d0d), Rgb(0x1c1716), Rgb(0x46332e), Rgb(0xece3d3), Rgb(0xb0a196), Rgb(0xff8a24), Rgb(0x7fbf8f),
      Rgb(0x2a1d10), Rgb(0x170c02), Rgb(0x241b19), Rgb(0x161111), Rgb(0x160f0c), Rgb(0x161111), Rgb(0x6d574e),
      Rgb(0x94877e), Rgb(0x8a6547), Rgb(0x5b4230) },
    { Rgb(0xdcd1b0), Rgb(0xcfc3a1), Rgb(0x9a8c6c), Rgb(0x221c14), Rgb(0x4a402e), Rgb(0xa3271c), Rgb(0x2f6b3b),
      Rgb(0xe3d9bc), Rgb(0xf3ecd8), Rgb(0xcfc3a1), Rgb(0xb9ad8c), Rgb(0x221c14), Rgb(0xc4b896), Rgb(0x7d7055),
      Rgb(0x665a44), Rgb(0xa88a78), Rgb(0xb5a585) },
    { Rgb(0x0c1512), Rgb(0x15130e), Rgb(0x4f4028), Rgb(0xf0e2b6), Rgb(0xc9c2a8), Rgb(0xffb347), Rgb(0x8fe0b0),
      Rgb(0x17382c), Rgb(0x1d1406), Rgb(0x2a2316), Rgb(0x15110b), Rgb(0x15110b), Rgb(0x100f0a), Rgb(0x6b5533),
      Rgb(0x958c74), Rgb(0x8b6c3c), Rgb(0x4f4028) },
};

static int look = 0;
static float scale = 1.0f;
static ImFont* fonts[3] {};
// The font's line is this much taller than the letter size the design speaks in
static constexpr float kLineFactor = (2189.0f + 600.0f) / 2048.0f;

void SetLook(int which) { look = std::clamp(which, 0, 2); }
const Palette& Colors() { return kPalettes[look]; }
void SetScale(float value) { scale = value; }
float Scale() { return scale; }

float u(float pixels)
{
    const float out = std::floor(pixels * scale + 0.5f);
    return out < 1.0f && pixels > 0.0f ? 1.0f : out;
}

ImU32 Fade(ImU32 color, float alpha)
{
    const auto a = (ImU32) std::clamp(alpha * 255.0f, 0.0f, 255.0f);
    return (color & ~IM_COL32_A_MASK) | (a << IM_COL32_A_SHIFT);
}

void LoadFonts()
{
    auto& io = ImGui::GetIO();

    // Still in this context's atlas?
    if (fonts[0] != nullptr && io.Fonts->Fonts.contains(fonts[0]))
        return;

    // Ours must not become the default font, other parts of OptiScaler draw with that
    if (io.FontDefault == nullptr)
        io.FontDefault = io.Fonts->Fonts.empty() ? io.Fonts->AddFontDefault() : io.Fonts->Fonts[0];

    struct Face
    {
        const unsigned char* data;
        int size;
    };
    const Face faces[] = { { kFontRegular, (int) sizeof(kFontRegular) },
                           { kFontSemiBold, (int) sizeof(kFontSemiBold) },
                           { kFontExtraBold, (int) sizeof(kFontExtraBold) } };

    for (int i = 0; i < 3; i++)
    {
        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;
        fonts[i] = io.Fonts->AddFontFromMemoryTTF((void*) faces[i].data, faces[i].size, 19.0f * kLineFactor, &config);
    }
}

void ForgetFonts()
{
    for (auto& font : fonts)
        font = nullptr;
}

ImFont* Font(Weight weight) { return fonts[(int) weight] != nullptr ? fonts[(int) weight] : ImGui::GetFont(); }
float FontPx(float size) { return std::max(8.0f, std::floor(size * kLineFactor * scale + 0.5f)); }

ImVec2 Measure(const char* text, float size, Weight weight, float wrap)
{
    return Font(weight)->CalcTextSizeA(FontPx(size), FLT_MAX, wrap, text);
}

ImVec2 Text(ImDrawList* draw, ImVec2 at, ImU32 color, const char* text, float size, Weight weight, float wrap)
{
    if (text == nullptr || *text == 0)
        return { 0.0f, 0.0f };
    at = ImVec2(std::floor(at.x), std::floor(at.y));
    draw->AddText(Font(weight), FontPx(size), at, color, text, nullptr, wrap);
    return Measure(text, size, weight, wrap);
}

void TextCentred(ImDrawList* draw, ImVec2 from, ImVec2 to, ImU32 color, const char* text, float size, Weight weight)
{
    const auto taken = Measure(text, size, weight);
    Text(draw, { from.x + (to.x - from.x - taken.x) * 0.5f, from.y + (to.y - from.y - taken.y) * 0.5f }, color, text,
         size, weight);
}

void TextRight(ImDrawList* draw, ImVec2 from, ImVec2 to, ImU32 color, const char* text, float size, Weight weight)
{
    const auto taken = Measure(text, size, weight);
    Text(draw, { to.x - taken.x, from.y + (to.y - from.y - taken.y) * 0.5f }, color, text, size, weight);
}

void TextCut(ImDrawList* draw, ImVec2 at, float width, ImU32 color, const char* text, float size, Weight weight)
{
    const auto taken = Measure(text, size, weight);
    if (taken.x <= width)
    {
        Text(draw, at, color, text, size, weight);
        return;
    }
    const float dots = Measure("...", size, weight).x;
    const char* end = text;
    const float used =
        Font(weight)->CalcTextSizeA(FontPx(size), std::max(1.0f, width - dots), 0.0f, text, nullptr, &end).x;
    draw->AddText(Font(weight), FontPx(size), at, color, text, end);
    draw->AddText(Font(weight), FontPx(size), { at.x + used, at.y }, color, "...");
}

Hit Area(const char* id, ImVec2 at, ImVec2 size, bool disabled)
{
    ImGui::SetCursorScreenPos(at);
    if (disabled)
        ImGui::BeginDisabled();
    const bool pressed =
        ImGui::InvisibleButton(id, { std::max(size.x, 1.0f), std::max(size.y, 1.0f) }, ImGuiButtonFlags_EnableNav);
    Hit hit;
    hit.pressed = pressed && !disabled;
    hit.hovered = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled);
    hit.focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    hit.held = ImGui::IsItemActive();
    if (disabled)
        ImGui::EndDisabled();
    return hit;
}

void Box(ImDrawList* draw, ImVec2 at, ImVec2 size, ImU32 fill, ImU32 border)
{
    const ImVec2 to { at.x + size.x, at.y + size.y };
    if (fill != 0)
        draw->AddRectFilled(at, to, fill);
    if (border != 0)
        draw->AddRect(at, to, border, 0.0f, 0, std::max(1.0f, std::floor(scale)));
}

static void Hover(bool* out, const Hit& hit)
{
    if (out != nullptr && (hit.hovered || hit.focused))
        *out = true;
}

int Segments(const char* id, ImVec2 at, float width, float height, const char* const* labels, int count, int chosen,
             unsigned offMask, float size, bool allOff, float gap, bool* hovered)
{
    int pressed = -1;
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const float space = u(gap);
    const float each = std::floor((width - space * (float) (count - 1)) / (float) count);

    ImGui::PushID(id);
    for (int i = 0; i < count; i++)
    {
        const ImVec2 from { at.x + (each + space) * (float) i, at.y };
        const ImVec2 box { i == count - 1 ? at.x + width - from.x : each, height };
        const bool off = allOff || (offMask & (1u << i)) != 0;
        ImGui::PushID(i);
        const auto hit = Area("s", from, box, off);
        ImGui::PopID();
        Hover(hovered, hit);
        if (hit.pressed)
            pressed = i;

        const bool on = i == chosen;
        ImU32 fill = on ? c.flare : off ? c.hull : c.back;
        ImU32 border = on ? c.flare : c.line;
        ImU32 text = on ? c.ink : off ? c.off : c.bone;
        if (on && allOff)
        {
            fill = border = c.offBack;
            text = c.bone;
        }
        if (!on && !off && (hit.hovered || hit.focused))
            border = c.flare;
        Box(draw, from, box, fill, border);
        TextCentred(draw, from, { from.x + box.x, from.y + box.y }, text, labels[i], size,
                    on ? Weight::SemiBold : Weight::Regular);
    }
    ImGui::PopID();
    return pressed;
}

int Tiles(const char* id, ImVec2 at, float width, const char* const* labels, const char* const* subs, int count,
          int chosen, bool allOff, bool* hovered)
{
    int pressed = -1;
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const float space = u(6);
    const float each = std::floor((width - space * (float) (count - 1)) / (float) count);
    const float height = u(74);

    ImGui::PushID(id);
    for (int i = 0; i < count; i++)
    {
        const ImVec2 from { at.x + (each + space) * (float) i, at.y };
        const ImVec2 to { i == count - 1 ? at.x + width : from.x + each, from.y + height };
        ImGui::PushID(i);
        const auto hit = Area("t", from, { to.x - from.x, height }, allOff);
        ImGui::PopID();
        Hover(hovered, hit);
        if (hit.pressed)
            pressed = i;

        const bool on = i == chosen;
        const ImU32 fill = on ? (allOff ? c.offBack : c.flare) : c.back;
        const ImU32 border = on ? fill : (hit.hovered || hit.focused) ? c.flare : c.line;
        Box(draw, from, { to.x - from.x, height }, fill, border);
        const ImU32 ink = on ? (allOff ? c.bone : c.ink) : allOff ? c.off : c.bone;
        TextCentred(draw, { from.x, from.y + u(8) }, { to.x, from.y + u(42) }, ink, labels[i], 21, Weight::SemiBold);
        TextCentred(draw, { from.x, from.y + u(40) }, { to.x, from.y + u(66) },
                    on       ? ink
                    : allOff ? c.off
                             : c.dim,
                    subs[i], 16);
    }
    ImGui::PopID();
    return pressed;
}

bool Switch(const char* id, ImVec2 at, bool on, bool disabled, bool* hovered)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const ImVec2 track { u(54), u(28) };
    const float height = u(42);
    const auto hit = Area(id, at, { track.x + u(12) + u(40), height }, disabled);
    Hover(hovered, hit);

    const ImVec2 from { at.x, at.y + std::floor((height - track.y) * 0.5f) };
    const ImU32 ink = disabled ? c.off : on ? c.patina : c.dim;
    Box(draw, from, track, c.back, disabled ? c.line : on ? c.patina : hit.hovered || hit.focused ? c.flare : c.line);
    const float knob = u(18);
    const ImVec2 k { from.x + (on ? track.x - knob - u(5) : u(5)), from.y + u(5) };
    draw->AddRectFilled(k, { k.x + knob, k.y + knob }, ink);
    Text(draw, { at.x + track.x + u(12), at.y + std::floor((height - Measure("On", 19).y) * 0.5f) },
         disabled ? c.off : c.bone, on ? "On" : "Off", 19);
    return hit.pressed;
}

bool CheckBox(const char* id, ImVec2 at, bool on, bool disabled, bool round, bool* hovered)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const float side = u(20);
    const auto hit = Area(id, at, { side, side }, disabled);
    Hover(hovered, hit);

    const ImU32 border = !disabled && (hit.hovered || hit.focused) ? c.flare : c.edge;
    const ImU32 mark = disabled ? c.offMain : c.flare;
    if (round)
    {
        const ImVec2 middle { at.x + side * 0.5f, at.y + side * 0.5f };
        draw->AddCircleFilled(middle, side * 0.5f, c.back);
        draw->AddCircle(middle, side * 0.5f, border);
        if (on)
            draw->AddCircleFilled(middle, side * 0.28f, mark);
    }
    else
    {
        Box(draw, at, { side, side }, c.back, border);
        if (on)
            draw->AddRectFilled({ at.x + u(4), at.y + u(4) }, { at.x + side - u(4), at.y + side - u(4) }, mark);
    }
    return hit.pressed;
}

bool Button(const char* id, ImVec2 at, ImVec2 size, const char* label, float textSize, bool disabled, bool* hovered)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const auto hit = Area(id, at, size, disabled);
    Hover(hovered, hit);
    Box(draw, at, size, c.back, !disabled && (hit.hovered || hit.focused) ? c.flare : c.line);
    TextCentred(draw, at, { at.x + size.x, at.y + size.y }, disabled ? c.off : c.bone, label, textSize);
    return hit.pressed;
}

bool CutButton(const char* id, ImVec2 at, ImVec2 size, const char* label, float textSize, bool filled, bool* hovered)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const auto hit = Area(id, at, size);
    Hover(hovered, hit);

    const float cut = u(9);
    const ImVec2 to { at.x + size.x, at.y + size.y };
    const ImVec2 points[] = { { at.x + cut, at.y }, { to.x, at.y }, { to.x, to.y - cut },
                              { to.x - cut, to.y }, { at.x, to.y }, { at.x, at.y + cut } };
    draw->AddConvexPolyFilled(points, 6, filled ? c.flare : c.back);
    if (!filled || hit.hovered || hit.focused)
        draw->AddPolyline(points, 6, hit.hovered || hit.focused ? c.bone : c.line, ImDrawFlags_Closed, 1.0f);
    TextCentred(draw, at, to, filled ? c.ink : c.bone, label, textSize, Weight::SemiBold);
    return hit.pressed;
}

static float Snap(float value, float least, float most, float step)
{
    if (step > 0.0f)
        value = least + std::round((value - least) / step) * step;
    return std::clamp(value, least, most);
}

// The line, the part filled, and a handle; ImGui's own handling of mouse and pad
static bool Handle(ImGuiID id, const ImRect& box, float& value, float least, float most, float step, bool disabled,
                   bool& letGo, bool* hovered)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = ImGui::GetCurrentWindow();

    const bool visible = ImGui::ItemAdd(box, id, nullptr, disabled ? ImGuiItemFlags_Disabled : 0);
    if (!visible)
        return false;

    const bool hover = ImGui::ItemHoverable(box, id, g.LastItemData.ItemFlags);
    if (hovered != nullptr && (ImGui::IsMouseHoveringRect(box.Min, box.Max) && ImGui::IsWindowHovered()))
        *hovered = true;
    if (hovered != nullptr && ImGui::IsItemFocused() && g.IO.NavVisible)
        *hovered = true;

    const bool clicked = hover && ImGui::IsMouseClicked(0, ImGuiInputFlags_None, id);
    if (!disabled && (clicked || g.NavActivateId == id))
    {
        if (clicked)
            ImGui::SetKeyOwner(ImGuiKey_MouseLeft, id);
        ImGui::SetActiveID(id, window);
        ImGui::SetFocusID(id, window);
        ImGui::FocusWindow(window);
        g.ActiveIdUsingNavDirMask |= (1 << ImGuiDir_Left) | (1 << ImGuiDir_Right);
    }

    float moved = value;
    ImRect grab;
    const bool changed = ImGui::SliderBehavior(box, id, ImGuiDataType_Float, &moved, &least, &most, "%.6f",
                                               ImGuiSliderFlags_NoRoundToFormat, &grab);
    if (changed)
    {
        value = Snap(moved, least, most, step);
        ImGui::MarkItemEdited(id);
    }
    if (ImGui::IsItemDeactivatedAfterEdit())
        letGo = true;
    ImGui::RenderNavCursor(box, id);
    return g.ActiveId == id;
}

static void DrawBar(ImVec2 at, ImVec2 size, float from, float to, bool disabled)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const float top = at.y + std::floor((size.y - u(6)) * 0.5f);
    draw->AddRectFilled({ at.x, top }, { at.x + size.x, top + u(6) }, c.line);
    draw->AddRectFilled({ at.x + size.x * from, top }, { at.x + size.x * to, top + u(6) },
                        disabled ? c.offMain : c.flare);
}

static void DrawHandle(ImVec2 at, ImVec2 size, float part, bool disabled)
{
    const auto& c = Colors();
    const float x = at.x + std::floor((size.x - u(10)) * part);
    const float top = at.y + std::floor((size.y - u(22)) * 0.5f);
    ImGui::GetWindowDrawList()->AddRectFilled({ x, top }, { x + u(10), top + u(22) }, disabled ? c.off : c.bone);
}

bool Bar(const char* id, ImVec2 at, ImVec2 size, float& value, float least, float most, float step, bool disabled,
         bool& letGo, bool* hovered)
{
    ImGui::SetCursorScreenPos(at);
    const ImRect box(at, { at.x + size.x, at.y + size.y });
    const ImGuiID item = ImGui::GetCurrentWindow()->GetID(id);
    ImGui::ItemSize(size);
    const bool moving = Handle(item, box, value, least, most, step, disabled, letGo, hovered);

    const float part = most > least ? std::clamp((value - least) / (most - least), 0.0f, 1.0f) : 0.0f;
    DrawBar(at, size, 0.0f, part, disabled);
    DrawHandle(at, size, part, disabled);
    return moving;
}

bool RangeBar(const char* id, ImVec2 at, ImVec2 size, float& low, float& high, float least, float most, float step,
              bool disabled, bool& letGo, bool* hovered)
{
    const float span = std::max(most - least, 0.0001f);
    bool moving = false;

    ImGui::PushID(id);
    // Each half answers to its own handle: the parts left and right of the middle between them
    const float middle = at.x + size.x * std::clamp(((low + high) * 0.5f - least) / span, 0.0f, 1.0f);
    const ImGuiID ids[2] = { ImGui::GetCurrentWindow()->GetID("low"), ImGui::GetCurrentWindow()->GetID("high") };
    float* values[2] = { &low, &high };
    const ImRect halves[2] = { { at, { std::max(middle, at.x + u(12)), at.y + size.y } },
                               { { std::min(middle + u(1), at.x + size.x - u(12)), at.y },
                                 { at.x + size.x, at.y + size.y } } };
    ImGui::SetCursorScreenPos(at);
    ImGui::ItemSize(size);
    for (int i = 0; i < 2; i++)
    {
        // The value under the mouse is that of the whole bar, so the handling gets the whole bar
        ImGuiContext& g = *GImGui;
        const ImRect whole(at, { at.x + size.x, at.y + size.y });
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (!ImGui::ItemAdd(halves[i], ids[i], nullptr, disabled ? ImGuiItemFlags_Disabled : 0))
            continue;
        const bool hover = ImGui::ItemHoverable(halves[i], ids[i], g.LastItemData.ItemFlags);
        if (hovered != nullptr && (hover || (ImGui::IsItemFocused() && g.IO.NavVisible)))
            *hovered = true;
        const bool clicked = hover && ImGui::IsMouseClicked(0, ImGuiInputFlags_None, ids[i]);
        if (!disabled && (clicked || g.NavActivateId == ids[i]))
        {
            if (clicked)
                ImGui::SetKeyOwner(ImGuiKey_MouseLeft, ids[i]);
            ImGui::SetActiveID(ids[i], window);
            ImGui::SetFocusID(ids[i], window);
            ImGui::FocusWindow(window);
            g.ActiveIdUsingNavDirMask |= (1 << ImGuiDir_Left) | (1 << ImGuiDir_Right);
        }
        float moved = *values[i];
        ImRect grab;
        if (ImGui::SliderBehavior(whole, ids[i], ImGuiDataType_Float, &moved, &least, &most, "%.6f",
                                  ImGuiSliderFlags_NoRoundToFormat, &grab))
        {
            moved = Snap(moved, least, most, step);
            *values[i] = i == 0 ? std::min(moved, high) : std::max(moved, low);
            ImGui::MarkItemEdited(ids[i]);
        }
        if (ImGui::IsItemDeactivatedAfterEdit())
            letGo = true;
        ImGui::RenderNavCursor(halves[i], ids[i]);
        moving |= g.ActiveId == ids[i];
    }
    ImGui::PopID();

    const float from = std::clamp((low - least) / span, 0.0f, 1.0f);
    const float to = std::clamp((high - least) / span, 0.0f, 1.0f);
    DrawBar(at, size, from, to, disabled);
    DrawHandle(at, size, from, disabled);
    DrawHandle(at, size, to, disabled);
    return moving;
}

int Stepper(const char* id, ImVec2 at, ImVec2 size, const char* value, bool disabled, bool* hovered)
{
    const auto& c = Colors();
    auto draw = ImGui::GetWindowDrawList();
    const float side = u(42);
    int step = 0;

    ImGui::PushID(id);
    for (int i = 0; i < 2; i++)
    {
        const ImVec2 from { i == 0 ? at.x : at.x + size.x - side, at.y };
        const auto hit = Area(i == 0 ? "less" : "more", from, { side, size.y }, disabled);
        Hover(hovered, hit);
        if (hit.pressed)
            step = i == 0 ? -1 : 1;
        Box(draw, from, { side, size.y }, c.back, !disabled && (hit.hovered || hit.focused) ? c.flare : c.line);
        const ImVec2 m { from.x + side * 0.5f, from.y + size.y * 0.5f };
        const float way = i == 0 ? -1.0f : 1.0f;
        draw->AddTriangleFilled({ m.x + way * u(5), m.y }, { m.x - way * u(5), m.y - u(7) },
                                { m.x - way * u(5), m.y + u(7) }, disabled ? c.off : c.dim);
    }
    ImGui::PopID();

    const ImVec2 from { at.x + side + u(4), at.y };
    const ImVec2 box { size.x - (side + u(4)) * 2.0f, size.y };
    Box(draw, from, box, c.back, c.line);
    TextCentred(draw, from, { from.x + box.x, from.y + box.y }, disabled ? c.off : c.bone, value, 19);
    return step;
}

float TagWidth(const char* text) { return Measure(text, 13).x + u(14); }

float Tag(ImDrawList* draw, ImVec2 at, const char* text)
{
    const auto& c = Colors();
    const ImVec2 size { TagWidth(text), u(20) };
    Box(draw, at, size, 0, c.line);
    TextCentred(draw, at, { at.x + size.x, at.y + size.y }, c.flare, text, 13);
    return size.x;
}
} // namespace Marauders::Ui
