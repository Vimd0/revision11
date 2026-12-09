#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places tall grass or ferns.
class WorldGenTallGrass : public WorldGenerator
{
public:
    WorldGenTallGrass(int i, int j);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int tallGrassID;
    int tallGrassMetadata;
};

} // namespace RevisionEngine

