#pragma once

#include "world/level/levelgen/structure/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Starts a scattered desert or jungle feature.
class StructureScatteredFeatureStart : public StructureStart
{
public:
    StructureScatteredFeatureStart(World* world, RevisionEngine::util::Random& random, int chunkX, int chunkZ);
};

} // namespace RevisionEngine