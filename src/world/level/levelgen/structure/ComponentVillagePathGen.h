#pragma once

#include "world/level/levelgen/structure/ComponentVillageRoadPiece.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentVillageStartPiece;
class StructureBoundingBox;
class World;

// Path piece of a village.
class ComponentVillagePathGen : public ComponentVillageRoadPiece
{
public:
    ComponentVillagePathGen(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static StructureBoundingBox* func_35087_a(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int averageGroundLevel;
    bool rolledForVillager;
};

} // namespace RevisionEngine

