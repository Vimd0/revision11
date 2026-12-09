#pragma once

#include "world/level/levelgen/structure/StructureComponent.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentNetherBridgeStartPiece;
class StructureNetherBridgePieceWeight;

// Base class for nether fortress pieces.
class ComponentNetherBridgePiece : public StructureComponent
{
public:
    ComponentNetherBridgePiece(int i);

protected:
    StructureComponent* func_40018_a(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1, bool flag);
    StructureComponent* func_40022_a(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag);
    StructureComponent* func_40019_b(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag);
    StructureComponent* func_40016_c(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag);

    static bool func_40021_a(StructureBoundingBox& bb);

private:
    int func_40017_a(std::vector<StructureNetherBridgePieceWeight*>& list);
    ComponentNetherBridgePiece* func_40020_a(ComponentNetherBridgeStartPiece* start, std::vector<StructureNetherBridgePieceWeight*>& mainPieces, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
};

} // namespace RevisionEngine

