#pragma once

#include "world/level/levelgen/structure/StructureNetherBridgePieceWeight.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentNetherBridgePiece;
class StructureComponent;

// Builds the corridors and rooms of a nether fortress.
class StructureNetherBridgePieces
{
public:
    static ComponentNetherBridgePiece* func_40688_a(StructureNetherBridgePieceWeight* weight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static std::vector<StructureNetherBridgePieceWeight*>& func_40689_a();
    static std::vector<StructureNetherBridgePieceWeight*>& func_40687_b();

private:
    static ComponentNetherBridgePiece* func_40690_b(StructureNetherBridgePieceWeight* weight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
};

} // namespace RevisionEngine

