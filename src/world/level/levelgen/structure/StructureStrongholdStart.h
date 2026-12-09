#pragma once

#include "world/level/levelgen/structure/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

class StructureStrongholdStart : public StructureStart
{
public:
    StructureStrongholdStart(World* world, RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

