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
};

struct Difficulty;

std::vector<std::string> Split(const char* text);

// The files our mod, the launcher and the lobby read. Looked at again once a second while the menu is open.
class Store
{
  public:
    // Finds the project folder through the note the launcher leaves beside the mod
    bool Find(const std::filesystem::path& gameFolder);
    bool Found() const { return !_root.empty(); }
    void Refresh(double nowMs);
    // Goes up when what was read may have changed, so what is worked out from it can be kept
    unsigned Version() const { return _version; }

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

    // The map's keys our mod reads, config/map_keys.txt, "name key" with 0 for none
    int MapKey(const char* name, int usual);
    bool SetMapKey(const char* name, int key);

    bool ApplyDifficulty(const Difficulty& difficulty);
    bool ResetAll();

    bool Exists(const char* file);
    bool Touch(const char* file);
    // Has our mod run one of its debug tools, as its F9 menu would
    bool Command(const char* action);
    bool Remove(const char* file);
    std::string LastLine(const char* file);

    // A whole file as it is, looked at again with the rest
    std::string Content(const std::string& file) { return Text(file); }

    // An order for our stand-in, which asks the server for the crew. The last answer is taken away first.
    bool Order(const std::string& order);

    // Saved sets: the raid, crew and map settings under a name, in config/sets
    static std::string SetName(const std::string& typed); // What can be a file's name, empty: nothing of it can
    std::vector<std::string> Sets();
    bool SaveSet(const std::string& name);
    bool LoadSet(const std::string& name);
    bool DeleteSet(const std::string& name);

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
    unsigned _version = 1;
    std::string _trouble;
};
} // namespace Marauders
