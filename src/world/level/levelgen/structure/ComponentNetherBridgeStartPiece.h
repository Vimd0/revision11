#pragma once

#include "world/level/levelgen/structure/ComponentNetherBridgeCrossing3.h"

#include <vector>

namespace RevisionEngine
{

class StructureNetherBridgePieceWeight;

// Extends Crossing3 as the initial piece; holds the piece weight lists.
class ComponentNetherBridgeStartPiece : public ComponentNetherBridgeCrossing3
{
public:
    StructureNetherBridgePieceWeight* field_40037_a;
    std::vector<StructureNetherBridgePieceWeight*> field_40035_b;
    std::vector<StructureNetherBridgePieceWeight*> field_40036_c;
    std::vector<StructureComponent*> field_40034_d;

    ComponentNetherBridgeStartPiece(RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

