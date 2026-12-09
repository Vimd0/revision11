#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places lava pockets in the Nether.
class WorldGenHellLava : public WorldGenerator
{
public:
    explicit WorldGenHellLava(int i);
    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int hellLavaID;
};

} // namespace RevisionEngine
