#pragma once

#include "world/level/levelgen/structure/MapGenStructure.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class SpawnListEntry;
class World;

// Places nether fortresses in the Nether.
class MapGenNetherBridge : public MapGenStructure
{
public:
    MapGenNetherBridge();

    std::vector<SpawnListEntry*>& func_40485_b();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    StructureStart* getStructureStart(int i, int j) override;

private:
    std::vector<SpawnListEntry*> field_40486_a;
    bool fortressSpotSelected = false;
    int fortressChunkX = 0;
    int fortressChunkZ = 0;
};

} // namespace RevisionEngine

