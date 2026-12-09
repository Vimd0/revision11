#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Grows a cluster of birch trees.
class WorldGenForest : public WorldGenerator
{
public:
    explicit WorldGenForest(bool flag);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

