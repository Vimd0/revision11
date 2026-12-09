#pragma once

#include "world/level/levelgen/structure/MapGenStructure.h"

#include <vector>

namespace RevisionEngine
{

class BiomeGenBase;
class ChunkCoordIntPair;
class StructureStart;

// Places strongholds at fixed ring positions.
class MapGenStronghold : public MapGenStructure
{
public:
    MapGenStronghold();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    std::vector<ChunkPosition*>* func_40482_a() override;
    StructureStart* getStructureStart(int i, int j) override;

private:
    std::vector<BiomeGenBase*> allowedBiomeGenBases;
    bool ranBiomeCheck;
    std::vector<ChunkCoordIntPair*> structureCoords;
};

} // namespace RevisionEngine

