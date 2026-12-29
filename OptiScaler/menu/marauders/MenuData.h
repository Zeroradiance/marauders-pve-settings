// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#pragma once

#include "PveStore.h"

namespace Marauders
{
// A value of OptiScaler's own settings. Every value goes in and out as a number.
struct Cfg
{
    bool (*has)();
    double (*get)();
    void (*set)(double);
    void (*reset)();
    double (*usual)(); // Not a number where OptiScaler decides
};

struct Item
{
    const char* id;
    // c switch, r one of two, R switch with its own reset, o list, m side by side, s bar, g bar with two handles,
    // k key, C colour, i and t text, b button, p shown only, f seen or not, I FSR inputs, W overlay row, w swatches
    char type;
    const char* label;
    const char* help;
    const char* cond; // "n:name" needs it, "x:words" no effect, "w:words" a warning
    float least;
    float most;
    float step;
    float usual;
    const char* format;
    const char* unit;
    const char* zero; // Said instead of the number at zeroAt
    float zeroAt;
    const char* options;  // Split by |
    const double* values; // Of the options, for OptiScaler's lists
    const Row* row;       // Kept in one of our files
    const Row* row2;      // The other end of a bar with two handles
    const Cfg* cfg;       // Kept in OptiScaler's settings; three of them for type I
    char when;            // 0 at once, 'r' next raid, 's' next game start
    bool reinit;          // The upscaler is made anew when it changes
};

struct Card
{
    const char* title;
    const char* cond;
    const char* kind; // Empty, or the table it is drawn as
    const Item* items;
    int count;
};

struct Page
{
    const char* tab;
    const char* id;
    const char* name;
    const char* group;
    const char* about;
    const Card* cards;
    int count;
};

struct PresetValue
{
    const char* id;
    float value;
};

struct Difficulty
{
    const char* name;
    const PresetValue* values; // Ends with a null id
};
} // namespace Marauders
