#pragma once

#include "world/level/levelgen/structure/ComponentStrongholdLeftTurn.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Right turn piece of a stronghold.
class ComponentStrongholdRightTurn : public ComponentStrongholdLeftTurn
{
public:
    static const int pieceClassTag;

    ComponentStrongholdRightTurn(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;
};

} // namespace RevisionEngine

