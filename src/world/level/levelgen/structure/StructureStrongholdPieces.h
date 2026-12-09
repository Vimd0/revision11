#pragma once

#include "world/level/levelgen/structure/StructureStrongholdStones.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentStrongholdStairs2;
class StructureComponent;

// Builds the rooms and corridors of a stronghold.
class StructureStrongholdPieces
{
public:
    static void prepareStructurePieces();
    static StructureComponent* func_35850_a(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static const void* func_40751_a(const void* class1);
    static StructureStrongholdStones* getStrongholdStones();
};

} // namespace RevisionEngine

