#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class ImageData;

enum class TerrainStyle
{
    Default = 0,
    Beta = 1,
    Pocket = 2
};

enum class PatchTarget
{
    Terrain,
    Items
};

enum class PatchMode
{
    Sprite,
    AtlasSprite,
    FullSheet
};

struct PatchEntry
{
    PatchTarget target = PatchTarget::Terrain;
    PatchMode mode = PatchMode::Sprite;
    int style = -1;
    int destX = 0;
    int destY = 0;
    std::string fileName;
};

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
