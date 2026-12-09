#pragma once

#include "world/level/levelgen/structure/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

class StructureVillageStart : public StructureStart
{
public:
    StructureVillageStart(World* world, RevisionEngine::util::Random& random, int i, int j, int k, int worldSizeBlocks = 0);

    bool isSizeableStructure() override;

private:
    bool hasMoreThanTwoComponents;
};

} // namespace RevisionEngine

