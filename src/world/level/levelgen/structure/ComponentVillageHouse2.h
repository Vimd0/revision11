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
class StructurePieceTreasure;
class World;

// House with a chest in a village.
class ComponentVillageHouse2 : public ComponentVillage
{
public:
    static const int pieceClassTag;

    ComponentVillageHouse2(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentVillageHouse2* func_35085_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

protected:
    int getVillagerType(int i) override;

private:
    static std::vector<StructurePieceTreasure*>& getLootTable();
    int averageGroundLevel;
    bool field_46001_c;
};

} // namespace RevisionEngine

