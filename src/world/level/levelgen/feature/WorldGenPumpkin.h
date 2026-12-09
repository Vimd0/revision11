#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places pumpkins on grass.
class WorldGenPumpkin : public WorldGenerator
{
public:
    WorldGenPumpkin();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

