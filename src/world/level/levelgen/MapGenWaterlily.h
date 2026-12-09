#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places water lilies on water surfaces.
class MapGenWaterlily : public WorldGenerator
{
public:
    MapGenWaterlily();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

