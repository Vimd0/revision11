#pragma once

#include "world/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

class StructureScatteredFeatureStart : public StructureStart
{
public:
    StructureScatteredFeatureStart(World* world, RevisionEngine::util::Random& random, int chunkX, int chunkZ);
};

} // namespace RevisionEngine