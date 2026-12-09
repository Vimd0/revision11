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

class StructurePieceTreasure;
class World;

// Corridor with a chest in a stronghold.
class ComponentStrongholdChestCorridor : public ComponentStronghold
{
public:
    static const int pieceClassTag;

    ComponentStrongholdChestCorridor(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentStronghold* func_40010_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    static std::vector<StructurePieceTreasure*>& getLootTable();

    EnumDoor field_40011_b;
    bool field_40012_c;
};

} // namespace RevisionEngine

