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

// Well of a village.
class ComponentVillageWell : public ComponentVillage
{
public:
    ComponentVillageWell(int i, RevisionEngine::util::Random& random, int j, int k);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    const bool field_35104_a;
    int averageGroundLevel;
};

} // namespace RevisionEngine

