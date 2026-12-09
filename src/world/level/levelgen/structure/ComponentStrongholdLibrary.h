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

// Library room of a stronghold.
class ComponentStrongholdLibrary : public ComponentStronghold
{
public:
    static const int pieceClassTag;

    ComponentStrongholdLibrary(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentStronghold* func_35055_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

protected:
    EnumDoor field_35058_a;

private:
    static std::vector<StructurePieceTreasure*>& getLootTable();

    bool field_35057_c;
};

} // namespace RevisionEngine

