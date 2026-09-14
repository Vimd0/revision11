#pragma once

#include "world/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenPumpkin : public WorldGenerator
{
public:
    WorldGenPumpkin();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

