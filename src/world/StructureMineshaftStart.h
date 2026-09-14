#pragma once

#include "world/StructureStart.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

class StructureMineshaftStart : public StructureStart
{
public:
    StructureMineshaftStart(World* world, RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

