// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#pragma once

#include <filesystem>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace Marauders
{
// Where a setting is kept
enum class Keep
{
    None,     // Can't be changed from here
    Tuning,   // config/ai_tuning.txt, "id=number", only what differs from the usual
    Upscaler, // config/upscaler.txt, "key=value"
    Layer,    // config/map_layers.txt, "name 0" or "name 1"
    File,     // A file of its own, the value on the first line
    Bridge,   // A file the mod looks for
};

enum class When
{
    Now,
    Raid,
    Start,
};

struct Row
{
    const char* id;
    const char* label;
    const char* help;
    char type; // c = switch, s = slider, o = choice, b = button, p = shown only
    Keep keep;
    const char* key;
    float least;
    float most;
    float step;
    float usual; // For a choice its place in the list
    const char* format;
    const char* zero; // Said instead of the number at zeroAt
    float zeroAt;
    const char* options; // Split by |
    const char* values;  // What is written for each option
    When when;
    const char* needs;   // Id of the switch that has to be on
    const char* only;    // dx11, nvidia or hull
    const char* blocked; // Why it can't be used
};

struct Card
{
    const char* title;
    const Row* rows;
    int count;
};

struct Page
{
    const char* id;
    const char* name;
    const char* group;
    bool thisPc; // Otherwise it counts for everyone in the raid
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

std::vector<std::string> Split(const char* text);

// The files our mod, the launcher and the lobby read. Looked at again once a second while the menu is open.
class Store
{
  public:
    // Finds the project folder through the note the launcher leaves beside the mod
    bool Find(const std::filesystem::path& gameFolder);
    bool Found() const { return !_root.empty(); }
    void Refresh(double nowMs);

    float Number(const Row& row);
    int Choice(const Row& row);
    bool On(const Row& row) { return Number(row) >= 0.5f; }
    bool Changed(const Row& row);

    bool SetNumber(const Row& row, float value);
    bool SetChoice(const Row& row, int index);
    bool Reset(const Row& row);

    std::string Upscaler(const std::string& key, const std::string& usual);
    // An empty value takes the line out
    bool SetUpscaler(const std::vector<std::pair<std::string, std::string>>& values);

    bool ApplyDifficulty(const Difficulty& difficulty);
    bool ResetAll();

    bool Exists(const char* file);
    bool Touch(const char* file);
    bool Remove(const char* file);
    std::string LastLine(const char* file);

    // Said when a file could not be written
    const std::string& Trouble() const { return _trouble; }

  private:
    using Lines = std::map<std::string, std::string>;

    std::filesystem::path Path(const std::string& file) const;
    const std::string& Text(const std::string& file);
    std::string Raw(const Row& row);
    bool SetRaw(const Row& row, const std::string& value, bool usual);
    // The file as it is now, to change a part of it. False when it is there but can't be read
    bool ReadForChange(const std::string& file, std::string& text);
    bool Write(const std::string& file, const std::string& text);
    bool ChangeLines(const std::string& file, char split, const Lines& values);

    std::filesystem::path _root;
    std::filesystem::path _bridge;
    std::map<std::string, std::string> _texts;
    std::map<std::string, Lines> _parsed;
    double _readAt = -1.0e9;
    std::string _trouble;
};
} // namespace Marauders
