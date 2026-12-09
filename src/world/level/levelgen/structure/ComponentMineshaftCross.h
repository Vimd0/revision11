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

// Crossing piece of a mineshaft.
class ComponentMineshaftCross : public StructureComponent
{
public:
    ComponentMineshaftCross(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static StructureBoundingBox* func_35071_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int field_35073_a;
    bool field_35072_b;
};

} // namespace RevisionEngine

