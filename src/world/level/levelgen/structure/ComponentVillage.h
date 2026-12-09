#pragma once

#include "world/level/levelgen/structure/StructureComponent.h"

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

// Base class for village pieces.
class ComponentVillage : public StructureComponent
{
protected:
    ComponentVillage(int i);

    StructureComponent* func_35077_a(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j);
    StructureComponent* func_35076_b(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j);
    int getAverageGroundLevel(World* world, StructureBoundingBox structureboundingbox);
    static bool canVillageGoDeeper(StructureBoundingBox structureboundingbox);
    void spawnVillagers(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l);
    virtual int getVillagerType(int i);

private:
    int villagersSpawned;
};

} // namespace RevisionEngine

