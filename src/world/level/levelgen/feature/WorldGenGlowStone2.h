#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Adds hanging glowstone to Nether ceilings.
class WorldGenGlowStone2 : public WorldGenerator
{
public:
    WorldGenGlowStone2();
    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine
