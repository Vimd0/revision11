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

// Room crossing piece of a stronghold.
class ComponentStrongholdRoomCrossing : public ComponentStronghold
{
public:
    static const int pieceClassTag;

    ComponentStrongholdRoomCrossing(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentStronghold* func_35059_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

protected:
    EnumDoor field_35062_a;
    int field_35060_b;

private:
    static std::vector<StructurePieceTreasure*>& getLootTable();
};

} // namespace RevisionEngine

