#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Adds glowstone to Nether ceilings.
class WorldGenGlowStone1 : public WorldGenerator
{
public:
    WorldGenGlowStone1();
    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine
