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

// Crossing piece of a stronghold.
class ComponentStrongholdCrossing : public ComponentStronghold
{
public:
    static const int pieceClassTag;

    ComponentStrongholdCrossing(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentStronghold* func_35039_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

protected:
    EnumDoor field_35044_a;

private:
    bool field_35042_b;
    bool field_35043_c;
    bool field_35040_d;
    bool field_35041_e;
};

} // namespace RevisionEngine

