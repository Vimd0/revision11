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

// Throne room of a nether fortress.
class ComponentNetherBridgeThrone : public ComponentNetherBridgePiece
{
public:
    static const int pieceClassTag;
    ComponentNetherBridgeThrone(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    static ComponentNetherBridgeThrone* func_40026_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    bool field_40027_a;
};

} // namespace RevisionEngine

