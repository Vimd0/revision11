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

// Large crossing piece of a nether fortress.
class ComponentNetherBridgeCrossing3 : public ComponentNetherBridgePiece
{
public:
    static const int pieceClassTag;
    ComponentNetherBridgeCrossing3(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentNetherBridgeCrossing3* func_40033_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

protected:
    ComponentNetherBridgeCrossing3(RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

