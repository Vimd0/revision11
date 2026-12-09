#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class ImageData;

// Texture pack style whose patches apply.
enum class TerrainStyle
{
    Default = 0,
    Beta = 1,
    Pocket = 2
};

// Texture sheet that a patch writes into.
enum class PatchTarget
{
    Terrain,
    Items
};

// How a patch is placed: one sprite, one atlas cell, or a full sheet.
enum class PatchMode
{
    Sprite,
    AtlasSprite,
    FullSheet
};

// One texture patch: target sheet, mode, style, destination and file name.
struct PatchEntry
{
    PatchTarget target = PatchTarget::Terrain;
    PatchMode mode = PatchMode::Sprite;
    int style = -1;
    int destX = 0;
    int destY = 0;
    std::string fileName;
};

// Loads the texture patch list and applies the patches to the terrain and item sheets.
class PatchManager
{
public:
    static PatchManager& instance();

    void reload();
    void apply(ImageData& image, const std::string& texturePath, int terrainStyle) const;

private:
    PatchManager() = default;

    void loadPatchFile(const std::string& path);
    void addEntry(const PatchEntry& entry);

    std::vector<PatchEntry> entries;
    bool loaded = false;
};

} // namespace RevisionEngine
