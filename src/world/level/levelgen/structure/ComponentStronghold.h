#pragma once

#include "world/level/block/EnumDoor.h"
#include "world/level/levelgen/structure/StructureComponent.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentStrongholdStairs2;
class StructureStrongholdPieces;
class World;

// Base class for stronghold pieces.
class ComponentStronghold : public StructureComponent
{
protected:
    ComponentStronghold(int i);

    void placeDoor(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, EnumDoor enumdoor, int i, int j, int k);
    EnumDoor getRandomDoor(RevisionEngine::util::Random& random);
    StructureComponent* func_35028_a(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j);
    StructureComponent* func_35032_b(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j);
    StructureComponent* func_35029_c(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j);

    static bool canStrongholdGoDeeper(StructureBoundingBox structureboundingbox);
};

} // namespace RevisionEngine

