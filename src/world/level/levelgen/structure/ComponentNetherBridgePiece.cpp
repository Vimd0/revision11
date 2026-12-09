#include "world/level/levelgen/structure/ComponentNetherBridgePiece.h"

#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureNetherBridgePieceWeight.h"
#include "world/level/levelgen/structure/StructureNetherBridgePieces.h"
#include "world/level/levelgen/structure/StructureNetherBridgeEnd.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "util/Random.h"

#include <algorithm>

namespace RevisionEngine
{

ComponentNetherBridgePiece::ComponentNetherBridgePiece(int i) : StructureComponent(i)
{
}

int ComponentNetherBridgePiece::func_40017_a(std::vector<StructureNetherBridgePieceWeight*>& list)
{
    bool flag = false;
    int totalWeight = 0;
    for (auto* weight : list)
    {
        if (weight->field_40695_d > 0 && weight->field_40698_c < weight->field_40695_d)
        {
            flag = true;
        }
        totalWeight += weight->field_40697_b;
    }
    return flag ? totalWeight : -1;
}

ComponentNetherBridgePiece* ComponentNetherBridgePiece::func_40020_a(
    ComponentNetherBridgeStartPiece* start,
    std::vector<StructureNetherBridgePieceWeight*>& mainPieces,
    std::vector<StructureComponent*>& list,
    RevisionEngine::util::Random& random,
    int i, int j, int k, int l, int i1)
{

    int totalWeight = func_40017_a(mainPieces);
    bool flag = totalWeight > 0 && i1 <= 30;
    int remaining = 0;

    while (remaining < 5 && flag)
    {
        ++remaining;
        int pick = random.nextInt(totalWeight);
        for (auto* weight : mainPieces)
        {
            pick -= weight->field_40697_b;
            if (pick < 0)
            {
                if (!weight->func_40693_a(i1) || (weight == start->field_40037_a && !weight->field_40696_e))
                {
                    break;
                }
                ComponentNetherBridgePiece* piece = StructureNetherBridgePieces::func_40688_a(weight, list, random, i, j, k, l, i1);
                if (piece != nullptr)
                {
                    ++weight->field_40698_c;
                    start->field_40037_a = weight;
                    if (!weight->func_40694_a())
                    {
                        auto it = std::find(mainPieces.begin(), mainPieces.end(), weight);
                        if (it != mainPieces.end())
                        {
                            mainPieces.erase(it);
                        }
                    }
                    return piece;
                }
            }
        }
    }

    StructureNetherBridgeEnd* endPiece = StructureNetherBridgeEnd::func_40023_a(list, random, i, j, k, l, i1);
    return endPiece;
}

StructureComponent* ComponentNetherBridgePiece::func_40018_a(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1, bool flag)
{
    if (std::abs(i - start->getBoundingBox().minX) > 112 || std::abs(k - start->getBoundingBox().minZ) > 112)
    {
        StructureNetherBridgeEnd* endPiece = StructureNetherBridgeEnd::func_40023_a(list, random, i, j, k, l, i1);
        return endPiece;
    }

    std::vector<StructureNetherBridgePieceWeight*>& pieceWeights = flag ? start->field_40036_c : start->field_40035_b;
    ComponentNetherBridgePiece* piece = func_40020_a(start, pieceWeights, list, random, i, j, k, l, i1 + 1);
    if (piece != nullptr)
    {
        list.push_back(piece);
        start->field_40034_d.push_back(piece);
    }
    return piece;
}

StructureComponent* ComponentNetherBridgePiece::func_40022_a(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag)
{
    switch (coordBaseMode)
    {
        case 2:
            return func_40018_a(start, list, random, boundingBox.minX + i, boundingBox.minY + j, boundingBox.minZ - 1, coordBaseMode, getComponentType(), flag);
        case 0:
            return func_40018_a(start, list, random, boundingBox.minX + i, boundingBox.minY + j, boundingBox.maxZ + 1, coordBaseMode, getComponentType(), flag);
        case 1:
            return func_40018_a(start, list, random, boundingBox.minX - 1, boundingBox.minY + j, boundingBox.minZ + i, coordBaseMode, getComponentType(), flag);
        case 3:
            return func_40018_a(start, list, random, boundingBox.maxX + 1, boundingBox.minY + j, boundingBox.minZ + i, coordBaseMode, getComponentType(), flag);
    }
    return nullptr;
}

StructureComponent* ComponentNetherBridgePiece::func_40019_b(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag)
{
    switch (coordBaseMode)
    {
        case 2:
            return func_40018_a(start, list, random, boundingBox.minX - 1, boundingBox.minY + i, boundingBox.minZ + j, 1, getComponentType(), flag);
        case 0:
            return func_40018_a(start, list, random, boundingBox.minX - 1, boundingBox.minY + i, boundingBox.minZ + j, 1, getComponentType(), flag);
        case 1:
            return func_40018_a(start, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.minZ - 1, 2, getComponentType(), flag);
        case 3:
            return func_40018_a(start, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.minZ - 1, 2, getComponentType(), flag);
    }
    return nullptr;
}

StructureComponent* ComponentNetherBridgePiece::func_40016_c(ComponentNetherBridgeStartPiece* start, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, bool flag)
{

    switch (coordBaseMode)
    {
        case 2:
            return func_40018_a(start, list, random, boundingBox.maxX + 1, boundingBox.minY + i, boundingBox.minZ + j, 3, getComponentType(), flag);
        case 0:
            return func_40018_a(start, list, random, boundingBox.maxX + 1, boundingBox.minY + i, boundingBox.minZ + j, 3, getComponentType(), flag);
        case 1:
            return func_40018_a(start, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.maxZ + 1, 0, getComponentType(), flag);
        case 3:
            return func_40018_a(start, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.maxZ + 1, 0, getComponentType(), flag);
    }
    return nullptr;
}

bool ComponentNetherBridgePiece::func_40021_a(StructureBoundingBox& bb)
{
    return bb.minY > 10;
}

} // namespace RevisionEngine
