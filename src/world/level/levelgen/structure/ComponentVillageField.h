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

// Wheat field of a village.
class ComponentVillageField : public ComponentVillage
{
public:
    static const int pieceClassTag;

    ComponentVillageField(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentVillageField* func_35080_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int averageGroundLevel;
};

} // namespace RevisionEngine

