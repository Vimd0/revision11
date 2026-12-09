#pragma once

#include "world/level/levelgen/structure/MapGenStructure.h"

#include <vector>

namespace RevisionEngine
{

class BiomeGenBase;
class StructureStart;

    // Places villages in suitable biomes.
    class MapGenVillage : public MapGenStructure
{
    public:
        MapGenVillage(int i, int worldSizeBlocks = 0); // worldSizeBlocks is the side length of a finite world (0 = unbounded).

        static std::vector<BiomeGenBase*>& villageSpawnBiomes();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    StructureStart* getStructureStart(int i, int j) override;

private:
    const int field_46060_f;
    const int worldSizeBlocks;
};

} // namespace RevisionEngine

