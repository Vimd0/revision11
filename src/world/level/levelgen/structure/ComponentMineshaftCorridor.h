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

// Corridor piece of a mineshaft.
class ComponentMineshaftCorridor : public StructureComponent
{
public:
    ComponentMineshaftCorridor(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static StructureBoundingBox* func_35066_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    bool field_35070_a;
    bool field_35068_b;
    bool field_35069_c;
    int field_35067_d;
};

} // namespace RevisionEngine

