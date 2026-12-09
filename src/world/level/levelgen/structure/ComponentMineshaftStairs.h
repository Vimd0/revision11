#pragma once

#include "world/level/levelgen/structure/StructureComponent.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Stair piece of a mineshaft.
class ComponentMineshaftStairs : public StructureComponent
{
public:
    ComponentMineshaftStairs(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static StructureBoundingBox* func_35027_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;
};

} // namespace RevisionEngine

