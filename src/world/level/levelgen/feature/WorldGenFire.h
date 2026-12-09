#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places fire on netherrack in the Nether.
class WorldGenFire : public WorldGenerator
{
public:
    WorldGenFire();
    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine
