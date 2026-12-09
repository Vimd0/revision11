#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Grows a small tree with leaves and vines.
class WorldGenTrees : public WorldGenerator
{
public:
    explicit WorldGenTrees(bool flag);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

