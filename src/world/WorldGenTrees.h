#pragma once

#include "world/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenTrees : public WorldGenerator
{
public:
    explicit WorldGenTrees(bool flag);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

