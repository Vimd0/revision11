#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenReed : public WorldGenerator
{
public:
    WorldGenReed();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

