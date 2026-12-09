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

// End piece of a nether fortress.
class StructureNetherBridgeEnd : public ComponentNetherBridgePiece
{
public:
    StructureNetherBridgeEnd(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j);

    void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random) override;
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

    static StructureNetherBridgeEnd* func_40023_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);

private:
    int field_40024_a;
};

} // namespace RevisionEngine

