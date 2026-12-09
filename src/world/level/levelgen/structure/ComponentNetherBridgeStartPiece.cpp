#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"

#include "world/level/levelgen/structure/StructureNetherBridgePieces.h"
#include "world/level/levelgen/structure/StructureNetherBridgePieceWeight.h"
#include "world/level/levelgen/structure/StructureComponent.h"

namespace RevisionEngine
{

ComponentNetherBridgeStartPiece::ComponentNetherBridgeStartPiece(RevisionEngine::util::Random& random, int i, int j) : ComponentNetherBridgeCrossing3(random, i, j), field_40037_a(nullptr)
{
    // Initialize main piece weights
    auto mainWeights = StructureNetherBridgePieces::func_40689_a();
    for (auto* w : mainWeights)
    {
        w->field_40698_c = 0;
        field_40035_b.push_back(w);
    }

    // Initialize branch piece weights
    auto branchWeights = StructureNetherBridgePieces::func_40687_b();
    for (auto* w : branchWeights)
    {
        w->field_40698_c = 0;
        field_40036_c.push_back(w);
    }
}

} // namespace RevisionEngine
