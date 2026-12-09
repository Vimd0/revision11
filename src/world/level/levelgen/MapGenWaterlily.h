#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

class MapGenWaterlily : public WorldGenerator
{
public:
    MapGenWaterlily();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

