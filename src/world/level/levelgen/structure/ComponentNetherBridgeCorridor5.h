#pragma once

#include "world/level/levelgen/structure/ComponentNetherBridgePiece.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Cross corridor piece of a nether fortress.
class ComponentNetherBridgeCorridor5 : public ComponentNetherBridgePiece
{
public:
    static const int pieceClassTag;
    ComponentNetherBridgeCorridor5(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentNetherBridgeCorridor5* func_40032_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;
};

} // namespace RevisionEngine

