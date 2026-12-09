#pragma once

#include "world/level/levelgen/structure/ComponentStronghold.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Corridor piece of a stronghold.
class ComponentStrongholdCorridor : public ComponentStronghold
{
public:
    ComponentStrongholdCorridor(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static StructureBoundingBox* func_35051_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    int field_35052_a;
};

} // namespace RevisionEngine

