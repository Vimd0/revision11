#pragma once

#include "world/level/levelgen/structure/ComponentStronghold.h"
#include "world/level/block/EnumDoor.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Stair piece of a stronghold.
class ComponentStrongholdStairs : public ComponentStronghold
{
public:
    static const int pieceClassTag;

    ComponentStrongholdStairs(int i, RevisionEngine::util::Random& random, int j, int k);
    ComponentStrongholdStairs(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentStronghold* getStrongholdStairsComponent(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    bool field_35036_a;
    EnumDoor doorType;
};

} // namespace RevisionEngine

