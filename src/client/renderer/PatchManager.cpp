#include "client/renderer/PatchManager.h"

#include "util/ImageData.h"
#include "locale/StringTranslate.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <system_error>

namespace RevisionEngine
{

namespace
{

bool parseStyleToken(const std::string& token, int& style)
{
    if (token == "default")
    {
        style = static_cast<int>(TerrainStyle::Default);
        return true;
    }
    if (token == "beta")
    {
        style = static_cast<int>(TerrainStyle::Beta);
        return true;
    }
    if (token == "pocket")
    {
        style = static_cast<int>(TerrainStyle::Pocket);
        return true;
    }
    return false;
}

std::string toLower(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c)
    {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

bool parseInteger(const std::string& token, int& value)
{
    if (token.empty())
    {
        return false;
    }
    char* end = nullptr;
    const long parsed = std::strtol(token.c_str(), &end, 10);
    if (end == token.c_str())
    {
        return false;
    }
    while (*end != '\0' && std::isspace(static_cast<unsigned char>(*end)))
    {
        ++end;
    }
    if (*end != '\0')
    {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

std::shared_ptr<std::vector<unsigned char>> readFileBytes(const std::string& path)
{
    std::ifstream in(std::filesystem::path(path), std::ios::binary | std::ios::ate);
    if (!in)
    {
        return nullptr;
    }
    const std::streamoff size = in.tellg();
    if (size <= 0)
    {
        return nullptr;
    }
    in.seekg(0, std::ios::beg);
    std::shared_ptr<std::vector<unsigned char>> bytes = std::make_shared<std::vector<unsigned char>>(static_cast<std::size_t>(size));
    in.read(reinterpret_cast<char*>(bytes->data()), size);
    if (!in)
    {
        return nullptr;
    }
    return bytes;
}

std::shared_ptr<ImageData> loadPatchImage(const std::string& fileName)
{
    const std::filesystem::path filePath(fileName);
    const std::string path = filePath.is_absolute() ? filePath.string() : StringTranslate::resourcePath("patches/" + fileName);
    std::shared_ptr<std::vector<unsigned char>> bytes = readFileBytes(path);
    if (bytes == nullptr)
    {
        std::fprintf(stderr, "PatchManager: image %s was not found; skipping\n", fileName.c_str());
        return nullptr;
    }
    std::shared_ptr<ImageData> image = ImageData::load(bytes->data(), bytes->size());
    if (image == nullptr)
    {
        std::fprintf(stderr, "PatchManager: image %s could not be decoded; skipping\n", fileName.c_str());
    }
    return image;
}

void copyPixelsRaw(ImageData& destination, const ImageData& source, int destX, int destY)
{
    for (int y = 0; y < source.height; y++)
    {
        const int ty = destY + y;
        if (ty < 0 || ty >= destination.height)
        {
            continue;
        }
        for (int x = 0; x < source.width; x++)
        {
            const int tx = destX + x;
            if (tx < 0 || tx >= destination.width)
            {
                continue;
            }
            destination.argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(destination.width) + static_cast<std::size_t>(tx)] = source.argb[static_cast<std::size_t>(y) * static_cast<std::size_t>(source.width) + static_cast<std::size_t>(x)];
        }
    }
}

void copyCellRaw(ImageData& destination, const ImageData& source, int cellX, int cellY)
{
    const int originX = cellX * 16;
    const int originY = cellY * 16;
    for (int y = 0; y < 16; y++)
    {
        const int ty = originY + y;
        if (ty < 0 || ty >= destination.height || ty >= source.height)
        {
            continue;
        }
        for (int x = 0; x < 16; x++)
        {
            const int tx = originX + x;
            if (tx < 0 || tx >= destination.width || tx >= source.width)
            {
                continue;
            }
            destination.argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(destination.width) + static_cast<std::size_t>(tx)] = source.argb[static_cast<std::size_t>(ty) * static_cast<std::size_t>(source.width) + static_cast<std::size_t>(tx)];
        }
    }
}

bool patchTargetForTexturePath(const std::string& texturePath, PatchTarget& target)
{
    std::string path = texturePath;
    if (path.rfind("##", 0) == 0)
    {
        path = path.substr(2);
    }
    else if (path.size() >= 2 && path.front() == '%')
    {
        const std::size_t end = path.find('%', 1);
        if (end != std::string::npos)
        {
            path = path.substr(end + 1);
        }
    }
    while (!path.empty() && (path.front() == '/' || path.front() == '\\'))
    {
        path.erase(path.begin());
    }
    path = toLower(path);
    if (path == "terrain.png")
    {
        target = PatchTarget::Terrain;
        return true;
    }
    if (path == "gui/items.png" || path == "items.png")
    {
        target = PatchTarget::Items;
        return true;
    }
    return false;
}

// A patch entry together with the image that it applies.
struct ResolvedPatch
{
    const PatchEntry* entry = nullptr;
    std::shared_ptr<ImageData> image;
};

void applyResolvedPatch(ImageData& destination, const ResolvedPatch& resolved)
{
    const PatchEntry& entry = *resolved.entry;
    const ImageData& patch = *resolved.image;

    if (entry.mode == PatchMode::AtlasSprite)
    {
        if (entry.destX < 0 || entry.destY < 0 || entry.destX * 16 + 16 > patch.width || entry.destY * 16 + 16 > patch.height)
        {
            std::fprintf(stderr, "PatchManager: %s has no cell %d,%d; skipping\n", entry.fileName.c_str(), entry.destX, entry.destY);
            return;
        }
        copyCellRaw(destination, patch, entry.destX, entry.destY);
    }
    else if (entry.mode == PatchMode::FullSheet)
    {
        copyPixelsRaw(destination, patch, 0, 0);
    }
    else
    {
        copyPixelsRaw(destination, patch, entry.destX * 16, entry.destY * 16);
    }
}

bool specificOverridesFallback(const PatchEntry& fallback, const ResolvedPatch& specific, const ImageData& destination)
{
    if (fallback.mode == PatchMode::FullSheet)
    {
        return specific.entry->mode == PatchMode::FullSheet && specific.image->width >= destination.width && specific.image->height >= destination.height;
    }
    if (specific.entry->mode == PatchMode::FullSheet)
    {
        return false;
    }
    return fallback.destX == specific.entry->destX && fallback.destY == specific.entry->destY;
}

} // namespace

PatchManager& PatchManager::instance()
{
    static PatchManager manager;
    return manager;
}

void PatchManager::reload()
{
    entries.clear();
    loaded = true;

    const std::vector<std::string> dirs = StringTranslate::resourceSearchDirs("patches");
    for (const std::string& dirPath : dirs)
    {
        std::vector<std::filesystem::path> files;
        std::error_code ec;
        std::filesystem::directory_iterator it(dirPath, ec);
        const std::filesystem::directory_iterator end;
        for (; !ec && it != end; it.increment(ec))
        {
            const std::filesystem::directory_entry& entry = *it;
            if (!entry.is_regular_file(ec) || ec)
            {
                continue;
            }
            if (toLower(entry.path().extension().string()) == ".txt")
            {
                files.push_back(entry.path());
            }
        }
        std::sort(files.begin(), files.end());
        for (const std::filesystem::path& file : files)
        {
            loadPatchFile(file.string());
        }
    }
}

void PatchManager::loadPatchFile(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
    {
        std::fprintf(stderr, "PatchManager: could not open %s\n", path.c_str());
        return;
    }

    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        std::istringstream lineStream(line);
        std::string command;
        if (!std::getline(lineStream, command, '|'))
        {
            continue;
        }

        if (command == "stop_now")
        {
            return;
        }

        PatchTarget target = PatchTarget::Terrain;
        bool isTarget = true;
        bool forceSheet = false;
        bool forceSprite = false;
        if (command == "terrain")
        {
            target = PatchTarget::Terrain;
        }
        else if (command == "items")
        {
            target = PatchTarget::Items;
        }
        else if (command == "terrain_sheet" || command == "terrain_full" || command == "terrain_atlas")
        {
            target = PatchTarget::Terrain;
            forceSheet = true;
        }
        else if (command == "items_sheet" || command == "items_full" || command == "items_atlas")
        {
            target = PatchTarget::Items;
            forceSheet = true;
        }
        else if (command == "terrain_sprite")
        {
            target = PatchTarget::Terrain;
            forceSprite = true;
        }
        else if (command == "items_sprite")
        {
            target = PatchTarget::Items;
            forceSprite = true;
        }
        else
        {
            isTarget = false;
        }
        if (!isTarget)
        {
            std::fprintf(stderr, "PatchManager: unknown command %s\n", command.c_str());
            continue;
        }

        std::string token;
        if (!std::getline(lineStream, token, '|'))
        {
            continue;
        }

        int explicitStyle = -1;
        if (parseStyleToken(token, explicitStyle))
        {
            if (!std::getline(lineStream, token, '|'))
            {
                continue;
            }
        }

        PatchEntry entry;
        entry.target = target;

        int x = 0;
        if (forceSheet)
        {
            if (parseInteger(token, x))
            {
                // terrain_sheet|beta|4|0|b_terrain.png: select the 16x16 cell at
                // 4,0 out of the supplied atlas and use it in the terrain sheet at that same cell.
                std::string yToken;
                std::string fileName;
                int y = 0;
                if (!std::getline(lineStream, yToken, '|') || !std::getline(lineStream, fileName, '|') || !parseInteger(yToken, y) || fileName.empty())
                {
                    std::fprintf(stderr, "PatchManager: %s needs file or x|y|file\n", command.c_str());
                    continue;
                }
                entry.mode = PatchMode::AtlasSprite;
                entry.destX = x;
                entry.destY = y;
                entry.fileName = fileName;
            }
            else if (token.empty())
            {
                continue;
            }
            else
            {
                entry.mode = PatchMode::FullSheet;
                entry.fileName = token;
            }
        }
        else if (parseInteger(token, x))
        {
            std::string yToken;
            std::string fileName;
            if (!std::getline(lineStream, yToken, '|'))
            {
                continue;
            }
            if (!std::getline(lineStream, fileName, '|'))
            {
                continue;
            }
            int y = 0;
            if (!parseInteger(yToken, y))
            {
                continue;
            }
            entry.mode = PatchMode::Sprite;
            entry.destX = x;
            entry.destY = y;
            entry.fileName = fileName;
        }
        else
        {
            if (forceSprite)
            {
                std::fprintf(stderr, "PatchManager: %s needs x|y|file\n", command.c_str());
                continue;
            }
            entry.mode = PatchMode::FullSheet;
            entry.fileName = token;
        }

        // Only an explicit beta/pocket token selects a mode. Everything else
        // (including an explicit default token) is a fallback for all modes.
        entry.style = explicitStyle;
        addEntry(entry);
    }
}

void PatchManager::addEntry(const PatchEntry& entry)
{
    entries.push_back(entry);
}

void PatchManager::apply(ImageData& image, const std::string& texturePath, int terrainStyle) const
{
    PatchTarget target = PatchTarget::Terrain;
    if (!patchTargetForTexturePath(texturePath, target))
    {
        return;
    }

    const int defaultStyle = static_cast<int>(TerrainStyle::Default);
    const bool defaultMode = terrainStyle == defaultStyle;
    std::vector<ResolvedPatch> fallbacks;
    std::vector<ResolvedPatch> specific;

    // Load valid images before deciding which fallbacks are shadowed.
    // Missing specific assets must not suppress the fallback they were meant to replace.
    for (const PatchEntry& entry : entries)
    {
        if (entry.target != target)
        {
            continue;
        }

        const bool fallback = entry.style < 0 || entry.style == defaultStyle;
        const bool styleSpecific = !defaultMode && entry.style == terrainStyle;
        if (!fallback && !styleSpecific)
        {
            continue;
        }

        std::shared_ptr<ImageData> patch = loadPatchImage(entry.fileName);
        if (patch == nullptr)
        {
            continue;
        }

        ResolvedPatch resolved{&entry, patch};
        (styleSpecific ? specific : fallbacks).push_back(resolved);
    }

    // Fallbacks are shared by default, Beta, and Pocket. Apply them first,
    // omitting only entries that a validated mode-specific patch replaces.
    for (const ResolvedPatch& fallback : fallbacks)
    {
        bool overwritten = false;
        for (const ResolvedPatch& overrideEntry : specific)
        {
            if (specificOverridesFallback(*fallback.entry, overrideEntry, image))
            {
                overwritten = true;
                break;
            }
        }
        if (!overwritten)
        {
            applyResolvedPatch(image, fallback);
        }
    }

    for (const ResolvedPatch& specificEntry : specific)
    {
        applyResolvedPatch(image, specificEntry);
    }
}

} // namespace RevisionEngine
