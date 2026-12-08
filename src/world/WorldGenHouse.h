#pragma once

#include "world/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenHouse : public WorldGenerator
{
public:
    WorldGenHouse();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine
