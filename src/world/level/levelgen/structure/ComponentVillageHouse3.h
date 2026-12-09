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

// Large house of a village.
class ComponentVillageHouse3 : public ComponentVillage
{
public:
    static const int pieceClassTag;

    ComponentVillageHouse3(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentVillageHouse3* func_35101_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int averageGroundLevel;
};

} // namespace RevisionEngine

