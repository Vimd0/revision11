#pragma once

#include "world/level/levelgen/structure/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Starts a nether fortress.
class StructureNetherBridgeStart : public StructureStart
{
public:
    StructureNetherBridgeStart(World* world, RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

