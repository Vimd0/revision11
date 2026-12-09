#include "world/level/levelgen/structure/StructureNetherBridgePieces.h"

#include "world/level/levelgen/structure/ComponentNetherBridgeCrossing.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCrossing2.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCrossing3.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor2.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor3.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor4.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor5.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeEntrance.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeNetherStalkRoom.h"
#include "world/level/levelgen/structure/ComponentNetherBridgePiece.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStairs.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStraight.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeThrone.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureNetherBridgePieceWeight.h"
#include "util/Random.h"

#include <vector>

namespace RevisionEngine
{

namespace
{
    std::vector<StructureNetherBridgePieceWeight*> mainPieceWeights;
    std::vector<StructureNetherBridgePieceWeight*> branchPieceWeights;
}

ComponentNetherBridgePiece* StructureNetherBridgePieces::func_40690_b(StructureNetherBridgePieceWeight* weight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{

    const void* class1 = weight->field_40699_a;
    ComponentNetherBridgePiece* obj = nullptr;

    if (class1 == &ComponentNetherBridgeStraight::pieceClassTag)
    {
        obj = ComponentNetherBridgeStraight::func_40029_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCrossing3::pieceClassTag)
    {
        obj = ComponentNetherBridgeCrossing3::func_40033_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCrossing::pieceClassTag)
    {
        obj = ComponentNetherBridgeCrossing::func_40028_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeStairs::pieceClassTag)
    {
        obj = ComponentNetherBridgeStairs::func_40031_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeThrone::pieceClassTag)
    {
        obj = ComponentNetherBridgeThrone::func_40026_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeEntrance::pieceClassTag)
    {
        obj = ComponentNetherBridgeEntrance::func_40030_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCorridor5::pieceClassTag)
    {
        obj = ComponentNetherBridgeCorridor5::func_40032_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCrossing2::pieceClassTag)
    {
        obj = ComponentNetherBridgeCrossing2::func_40025_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCorridor2::pieceClassTag)
    {
        obj = ComponentNetherBridgeCorridor2::func_40041_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCorridor::pieceClassTag)
    {
        obj = ComponentNetherBridgeCorridor::func_40038_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCorridor3::pieceClassTag)
    {
        obj = ComponentNetherBridgeCorridor3::func_40042_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeCorridor4::pieceClassTag)
    {
        obj = ComponentNetherBridgeCorridor4::func_40039_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentNetherBridgeNetherStalkRoom::pieceClassTag)
    {
        obj = ComponentNetherBridgeNetherStalkRoom::func_40040_a(list, random, i, j, k, l, i1);
    }

    return obj;
}

ComponentNetherBridgePiece* StructureNetherBridgePieces::func_40688_a(StructureNetherBridgePieceWeight* weight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{

    return func_40690_b(weight, list, random, i, j, k, l, i1);
}

std::vector<StructureNetherBridgePieceWeight*>& StructureNetherBridgePieces::func_40689_a()
{
    if (mainPieceWeights.empty())
    {
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeStraight::pieceClassTag, 30, 0, true));
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCrossing3::pieceClassTag, 10, 4));
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCrossing::pieceClassTag, 10, 4));
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeStairs::pieceClassTag, 10, 3));
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeThrone::pieceClassTag, 5, 2));
        mainPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeEntrance::pieceClassTag, 5, 1));
    }
    return mainPieceWeights;
}

std::vector<StructureNetherBridgePieceWeight*>& StructureNetherBridgePieces::func_40687_b()
{
    if (branchPieceWeights.empty())
    {
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCorridor5::pieceClassTag, 25, 0, true));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCrossing2::pieceClassTag, 15, 5));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCorridor2::pieceClassTag, 5, 10));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCorridor::pieceClassTag, 5, 10));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCorridor3::pieceClassTag, 10, 3, true));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeCorridor4::pieceClassTag, 7, 2));
        branchPieceWeights.push_back(new StructureNetherBridgePieceWeight(&ComponentNetherBridgeNetherStalkRoom::pieceClassTag, 5, 2));
    }
    return branchPieceWeights;
}

} // namespace RevisionEngine
