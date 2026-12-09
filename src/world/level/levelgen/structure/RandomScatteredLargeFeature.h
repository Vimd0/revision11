#pragma once

#include "world/level/levelgen/structure/MapGenStructure.h"

#include <vector>

namespace RevisionEngine
{

class BiomeGenBase;
class StructureStart;

class RandomScatteredLargeFeature : public MapGenStructure
{
public:
    RandomScatteredLargeFeature();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    StructureStart* getStructureStart(int i, int j) override;

private:
    std::vector<BiomeGenBase*> allowedBiomes;
};

} // namespace RevisionEngine