#pragma once

#include "world/level/levelgen/structure/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Starts a mineshaft with a room and corridors.
class StructureMineshaftStart : public StructureStart
{
public:
    StructureMineshaftStart(World* world, RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

