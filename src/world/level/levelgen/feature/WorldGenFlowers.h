#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// up to 64 copies of the given plant block id near the target position.
class WorldGenFlowers : public WorldGenerator
{
public:
    explicit WorldGenFlowers(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int plantBlockId;
};

} // namespace RevisionEngine

