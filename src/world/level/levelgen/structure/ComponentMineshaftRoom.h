#pragma once

#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Room piece of a mineshaft.
class ComponentMineshaftRoom : public StructureComponent
{
public:
    ComponentMineshaftRoom(int i, RevisionEngine::util::Random& random, int j, int k);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    std::vector<StructureBoundingBox> field_35065_a;
};

} // namespace RevisionEngine

