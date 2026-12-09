#pragma once

#include "world/level/levelgen/structure/ComponentVillage.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class StructureBoundingBox;
class World;

// House with a garden in a village.
class ComponentVillageHouse4_Garden : public ComponentVillage
{
public:
    static const int pieceClassTag;

    ComponentVillageHouse4_Garden(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentVillageHouse4_Garden* func_35082_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int averageGroundLevel;
    const bool field_35083_b;
};

} // namespace RevisionEngine

