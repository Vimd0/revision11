#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places cactus columns on sand.
class WorldGenCactus : public WorldGenerator
{
public:
    WorldGenCactus();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

