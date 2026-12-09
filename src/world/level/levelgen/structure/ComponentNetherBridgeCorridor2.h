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

// Open corridor piece of a nether fortress.
class ComponentNetherBridgeCorridor2 : public ComponentNetherBridgePiece
{
public:
    static const int pieceClassTag;
    ComponentNetherBridgeCorridor2(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentNetherBridgeCorridor2* func_40041_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;
};

} // namespace RevisionEngine

