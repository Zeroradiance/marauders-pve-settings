// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
#include "pch.h"
#include "PveStore.h"
#include "MenuData.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>

namespace Marauders
{
static constexpr const char* TuningFile = "config/ai_tuning.txt";
static constexpr const char* UpscalerFile = "config/upscaler.txt";
static constexpr const char* LayerFile = "config/map_layers.txt";
static constexpr const char* MapKeyFile = "config/map_keys.txt";
static constexpr double ReadEveryMs = 1000.0;

static constexpr const char* SetFolder = "config/sets";
// Raid settings kept in files of their own, saved with a set
static constexpr const char* SetFiles[] = { "config/raid_length.txt", "config/gate_time.txt" };

static std::string Trim(const std::string& text)
{
    const auto from = text.find_first_not_of(" \t\r\n");
    if (from == std::string::npos)
        return {};
    return text.substr(from, text.find_last_not_of(" \t\r\n") - from + 1);
}

static std::string ReadAll(const std::filesystem::path& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return {};
    return { std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
}

std::vector<std::string> Split(const char* text)
{
    std::vector<std::string> parts;
    if (text == nullptr || *text == 0)
        return parts;

    std::stringstream in(text);
    std::string part;
    while (std::getline(in, part, '|'))
        parts.push_back(part);
    return parts;
}

// 0.35, 2 or 1500, without the zeros a float leaves behind
static std::string Plain(float value)
{
    char text[48];
    snprintf(text, sizeof(text), "%.4f", value);
    std::string out = text;
    out.erase(out.find_last_not_of('0') + 1);
    if (!out.empty() && out.back() == '.')
        out.pop_back();
    return out == "-0" ? "0" : out;
}

static bool Same(float a, float b) { return std::abs(a - b) < 0.0005f; }

bool Store::Find(const std::filesystem::path& gameFolder)
{
    std::error_code error;
    const auto note = gameFolder / L"Mods" / L"PvEMod" / L"dlls" / L"pveproject.txt";
    std::string first = ReadAll(note);
    first = Trim(first.substr(0, first.find('\n')));
    if (first.empty())
        return false;

    const std::filesystem::path root(std::u8string(first.begin(), first.end()));
    if (!std::filesystem::is_directory(root / L"config", error))
        return false;

    _root = root;
    _bridge = root / L"bridge";

    // The second copy of the game on one PC has a bridge folder of its own
    wchar_t own[MAX_PATH] {};
    const DWORD length = GetEnvironmentVariableW(L"PVE_BRIDGE", own, MAX_PATH);
    if (length > 0 && length < MAX_PATH)
        _bridge = own;

    return true;
}

void Store::Refresh(double nowMs)
{
    if (nowMs - _readAt < ReadEveryMs)
        return;
    _readAt = nowMs;
    _texts.clear();
    _parsed.clear();
    _version++;
}

std::filesystem::path Store::Path(const std::string& file) const
{
    if (file.starts_with("bridge/"))
        return _bridge / file.substr(7);
    return _root / file;
}

const std::string& Store::Text(const std::string& file)
{
    const auto known = _texts.find(file);
    if (known != _texts.end())
        return known->second;
    return _texts[file] = Found() ? ReadAll(Path(file)) : std::string();
}

bool Store::ReadForChange(const std::string& file, std::string& text)
{
    text.clear();
    if (!Found())
        return true; // Write says why nothing is saved

    std::error_code error;
    const auto path = Path(file);
    if (!std::filesystem::exists(path, error) && !error)
        return true;

    std::ifstream in(path, std::ios::binary);
    if (in)
        text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    if (!in || in.bad())
    {
        // Writing now would lose every other line in it
        _trouble = "Couldn't read " + file + ", so it is left as it is";
        return false;
    }
    return true;
}

bool Store::Write(const std::string& file, const std::string& text)
{
    _trouble.clear();
    if (!Found())
    {
        _trouble = "Our mod's folder was not found, so nothing was saved.";
        return false;
    }

    // Whole or not at all: the mod reads these files at any moment
    const auto path = Path(file);
    std::error_code made;
    std::filesystem::create_directories(path.parent_path(), made);
    auto part = path;
    part += L".part";
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        out << text;
        out.close();
        if (!out)
        {
            _trouble = "Couldn't write " + file;
            return false;
        }
    }
    if (!MoveFileExW(part.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING))
    {
        std::error_code error;
        std::filesystem::remove(part, error);
        _trouble = "Couldn't write " + file;
        return false;
    }

    _texts[file] = text;
    _parsed.erase(file);
    _version++;
    return true;
}

// Changes the lines named and leaves every other line as it is. An empty value takes the line out.
int Store::MapKey(const char* name, int usual)
{
    std::stringstream in(Text(MapKeyFile));
    std::string line;
    while (std::getline(in, line))
    {
        const auto at = line.find(' ');
        if (at != std::string::npos && Trim(line.substr(0, at)) == name)
            return std::atoi(line.c_str() + at + 1);
    }
    return usual;
}

bool Store::SetMapKey(const char* name, int key)
{
    return ChangeLines(MapKeyFile, ' ', { { name, std::to_string(key) } });
}

bool Store::ChangeLines(const std::string& file, char split, const Lines& values)
{
    // Not from memory: the launcher or the game may have written since
    std::string text;
    if (!ReadForChange(file, text))
        return false;
    std::stringstream in(text);
    std::string out, line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const auto at = line.find(split);
        if (at == std::string::npos || !values.contains(Trim(line.substr(0, at))))
            out += line + "\n";
    }
    for (const auto& [key, value] : values)
    {
        if (!value.empty())
            out += key + split + value + "\n";
    }
    return Write(file, out);
}

static const char* FileOf(const Row& row)
{
    switch (row.keep)
    {
    case Keep::Tuning:
        return TuningFile;
    case Keep::Upscaler:
        return UpscalerFile;
    case Keep::Layer:
        return LayerFile;
    default:
        return row.key;
    }
}

// What the file says, empty when it says nothing
std::string Store::Raw(const Row& row)
{
    if (row.keep == Keep::None || row.keep == Keep::Bridge)
        return {};

    const std::string file = FileOf(row);
    if (row.keep == Keep::File)
    {
        const auto& text = Text(file);
        return Trim(text.substr(0, text.find('\n')));
    }

    auto known = _parsed.find(file);
    if (known == _parsed.end())
    {
        Lines lines;
        std::stringstream in(Text(file));
        std::string line;
        const char split = row.keep == Keep::Layer ? ' ' : '=';
        while (std::getline(in, line))
        {
            const auto at = line.find(split);
            if (at != std::string::npos)
                lines[Trim(line.substr(0, at))] = Trim(line.substr(at + 1)); // A later line wins
        }
        known = _parsed.emplace(file, std::move(lines)).first;
    }
    const auto found = known->second.find(row.key);
    return found == known->second.end() ? std::string() : found->second;
}

float Store::Number(const Row& row)
{
    const auto raw = Raw(row);
    char* end = nullptr;
    const float value = std::strtof(raw.c_str(), &end);
    if (raw.empty() || end == raw.c_str() || !std::isfinite(value))
        return row.usual;
    return row.type == 's' ? std::clamp(value, row.least, row.most) : value;
}

int Store::Choice(const Row& row)
{
    const auto raw = Raw(row);
    const auto values = Split(row.values);
    for (size_t i = 0; i < values.size(); i++)
    {
        if (_stricmp(values[i].c_str(), raw.c_str()) == 0)
            return (int) i;
    }
    // The mod takes a missing upscaler file for off
    if (row.keep == Keep::Upscaler && strcmp(row.key, "mode") == 0)
        return 0;
    return (int) row.usual;
}

bool Store::Changed(const Row& row)
{
    if (row.keep != Keep::Tuning)
        return false;
    return !Same(Number(row), row.usual);
}

bool Store::SetRaw(const Row& row, const std::string& value, bool usual)
{
    switch (row.keep)
    {
    case Keep::Tuning:
        return ChangeLines(TuningFile, '=', { { row.key, usual ? std::string() : value } });
    case Keep::Upscaler:
    {
        const bool always = strcmp(row.key, "mode") == 0 || strcmp(row.key, "preset") == 0;
        return ChangeLines(UpscalerFile, '=', { { row.key, usual && !always ? std::string() : value } });
    }
    case Keep::Layer:
        return ChangeLines(LayerFile, ' ', { { row.key, value } });
    case Keep::File:
        // No file means an ordinary raid
        if (usual && strcmp(row.id, "condition") == 0)
            return Remove(row.key);
        return Write(row.key, value + "\n");
    default:
        return false;
    }
}

bool Store::SetNumber(const Row& row, float value)
{
    if (row.type == 's')
    {
        if (row.step > 0.0f)
            value = row.least + std::round((value - row.least) / row.step) * row.step;
        value = std::clamp(value, row.least, row.most);
    }
    return SetRaw(row, Plain(value), Same(value, row.usual));
}

bool Store::SetChoice(const Row& row, int index)
{
    const auto values = Split(row.values);
    if (index < 0 || index >= (int) values.size())
        return false;
    return SetRaw(row, values[index], index == (int) row.usual);
}

bool Store::Reset(const Row& row)
{
    return row.type == 'o' ? SetChoice(row, (int) row.usual) : SetNumber(row, row.usual);
}

std::string Store::Upscaler(const std::string& key, const std::string& usual)
{
    const Row row { "", "", "", 'p', Keep::Upscaler, key.c_str() };
    const auto raw = Raw(row);
    return raw.empty() ? usual : raw;
}

bool Store::SetUpscaler(const std::vector<std::pair<std::string, std::string>>& values)
{
    return ChangeLines(UpscalerFile, '=', Lines(values.begin(), values.end()));
}

// The switches under Features stay as they are. The rest goes back to the usual, then the preset's values go in.
bool Store::ApplyDifficulty(const Difficulty& difficulty)
{
    std::string text;
    if (!ReadForChange(TuningFile, text))
        return false;
    std::stringstream in(text);
    std::string out, line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.starts_with("Features:"))
            out += line + "\n";
    }
    for (auto value = difficulty.values; value->id != nullptr; value++)
        out += std::string(value->id) + "=" + Plain(value->value) + "\n";
    return Write(TuningFile, out);
}

bool Store::ResetAll() { return Write(TuningFile, ""); }

bool Store::Exists(const char* file)
{
    std::error_code error;
    return Found() && std::filesystem::exists(Path(file), error);
}

bool Store::Touch(const char* file) { return Write(file, ""); }

// The mod takes the file within a second and removes it
bool Store::Command(const char* action) { return Write("bridge/debug_cmd", std::string(action) + "\n"); }

bool Store::Remove(const char* file)
{
    if (!Found())
        return false;
    std::error_code error;
    std::filesystem::remove(Path(file), error);
    _texts.erase(file);
    _parsed.erase(file);
    _version++;
    if (error)
        _trouble = std::string("Couldn't remove ") + file;
    return !error;
}

std::string Store::LastLine(const char* file)
{
    const auto known = _texts.find(file);
    if (known != _texts.end())
        return known->second;

    // Only the end of it: a log can be long
    std::string last;
    std::ifstream in(Path(file), std::ios::binary | std::ios::ate);
    if (Found() && in)
    {
        const std::streamoff size = in.tellg();
        const std::streamoff from = size > 512 ? size - 512 : 0;
        in.seekg(from);
        std::string text { std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
        text = Trim(text);
        last = text.substr(text.find_last_of('\n') == std::string::npos ? 0 : text.find_last_of('\n') + 1);
    }
    return _texts[file] = last;
}

bool Store::Order(const std::string& order)
{
    Remove("bridge/crew_said");
    return Write("bridge/crew_ask", order + "\n");
}

std::string Store::SetName(const std::string& typed)
{
    std::string name;
    for (const char c : typed)
    {
        if (std::isalnum((unsigned char) c) || c == ' ' || c == '-' || c == '_')
            name += c;
    }
    return Trim(name);
}

static std::string SetPath(const std::string& name) { return std::string(SetFolder) + "/" + name + ".txt"; }

std::vector<std::string> Store::Sets()
{
    std::vector<std::string> names;
    if (!Found())
        return names;
    std::error_code error;
    for (std::filesystem::directory_iterator at(Path(SetFolder), error), end; !error && at != end; at.increment(error))
    {
        const auto& path = at->path();
        if (path.extension() != L".txt")
            continue;
        // A file named by hand in another alphabet has no name we can write
        const auto stem = path.stem().wstring();
        if (std::all_of(stem.begin(), stem.end(), [](wchar_t c) { return c < 128; }))
            names.emplace_back(stem.begin(), stem.end());
    }
    std::sort(names.begin(), names.end());
    return names;
}

bool Store::SaveSet(const std::string& name)
{
    std::string text;
    if (name.empty() || !ReadForChange(TuningFile, text))
        return false;
    if (!text.empty() && text.back() != '\n')
        text += "\n";
    for (const auto file : SetFiles)
    {
        std::string held;
        if (!ReadForChange(file, held))
            return false;
        text += std::string("@") + file + "=" + Trim(held.substr(0, held.find('\n'))) + "\n";
    }
    return Write(SetPath(name), text);
}

bool Store::LoadSet(const std::string& name)
{
    std::string text;
    if (name.empty() || !Exists(SetPath(name).c_str()) || !ReadForChange(SetPath(name), text))
        return false;
    std::stringstream in(text);
    std::string tuning, line;
    Lines files;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const auto at = line.find('=');
        if (!line.starts_with("@"))
            tuning += line + "\n";
        else if (at != std::string::npos)
            files[line.substr(1, at - 1)] = line.substr(at + 1);
    }
    if (!Write(TuningFile, tuning))
        return false;
    // Only the files we save, whatever else a set names
    for (const auto file : SetFiles)
    {
        const auto found = files.find(file);
        if (found == files.end())
            continue;
        if (found->second.empty() ? !Remove(file) : !Write(file, found->second + "\n"))
            return false;
    }
    return true;
}

bool Store::DeleteSet(const std::string& name) { return !name.empty() && Remove(SetPath(name).c_str()); }
} // namespace Marauders
