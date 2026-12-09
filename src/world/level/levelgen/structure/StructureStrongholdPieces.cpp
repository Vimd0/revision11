#include "world/level/levelgen/structure/StructureStrongholdPieces.h"

#include <algorithm>
#include <cstdlib>

#include "world/level/levelgen/structure/ComponentStrongholdChestCorridor.h"
#include "world/level/levelgen/structure/ComponentStrongholdCorridor.h"
#include "world/level/levelgen/structure/ComponentStrongholdCrossing.h"
#include "world/level/levelgen/structure/ComponentStrongholdLeftTurn.h"
#include "world/level/levelgen/structure/ComponentStrongholdLibrary.h"
#include "world/level/levelgen/structure/ComponentStrongholdPortalRoom.h"
#include "world/level/levelgen/structure/ComponentStrongholdPrison.h"
#include "world/level/levelgen/structure/ComponentStrongholdRightTurn.h"
#include "world/level/levelgen/structure/ComponentStrongholdRoomCrossing.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairsStraight.h"
#include "world/level/levelgen/structure/ComponentStrongholdStraight.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureStrongholdPieceWeight.h"
#include "world/level/levelgen/structure/StructureStrongholdPieceWeight2.h"
#include "world/level/levelgen/structure/StructureStrongholdPieceWeight3.h"
#include "world/level/levelgen/structure/StructureStrongholdStones.h"
#include "util/Random.h"

namespace RevisionEngine
{

namespace
{

std::vector<StructureStrongholdPieceWeight*> pieceWeightArray;
std::vector<StructureStrongholdPieceWeight*> structurePieceList;
const void* field_40752_d = nullptr;
int totalWeight = 0;
StructureStrongholdStones* field_35854_d = nullptr;
bool strongholdPiecesInitialized = false;

void ensureStrongholdPiecesInitialized()
{
    if (strongholdPiecesInitialized)
    {
        return;
    }
    strongholdPiecesInitialized = true;
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdStraight::pieceClassTag, 40, 0));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdPrison::pieceClassTag, 5, 5));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdLeftTurn::pieceClassTag, 20, 0));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdRightTurn::pieceClassTag, 20, 0));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdRoomCrossing::pieceClassTag, 10, 6));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdStairsStraight::pieceClassTag, 5, 5));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdStairs::pieceClassTag, 5, 5));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdCrossing::pieceClassTag, 5, 4));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight(&ComponentStrongholdChestCorridor::pieceClassTag, 5, 4));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight2(&ComponentStrongholdLibrary::pieceClassTag, 10, 2));
    pieceWeightArray.push_back(new StructureStrongholdPieceWeight3(&ComponentStrongholdPortalRoom::pieceClassTag, 20, 1));
    field_35854_d = new StructureStrongholdStones(nullptr);
}

bool canAddStructurePieces()
{
    bool flag = false;
    totalWeight = 0;
    for (auto* structurestrongholdpieceweight : structurePieceList)
    {
        if (structurestrongholdpieceweight->instancesLimit > 0 && structurestrongholdpieceweight->instancesSpawned < structurestrongholdpieceweight->instancesLimit)
        {
            flag = true;
        }
        totalWeight += structurestrongholdpieceweight->pieceWeight;
    }

    return flag;
}

ComponentStronghold* getStrongholdComponentFromWeightedPiece(const void* class1, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    ComponentStronghold* obj = nullptr;
    if (class1 == &ComponentStrongholdStraight::pieceClassTag)
    {
        obj = ComponentStrongholdStraight::func_35047_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdPrison::pieceClassTag)
    {
        obj = ComponentStrongholdPrison::func_35063_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdLeftTurn::pieceClassTag)
    {
        obj = ComponentStrongholdLeftTurn::func_35045_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdRightTurn::pieceClassTag)
    {
        // Java's ComponentStrongholdRightTurn.func_35045_a resolves to the inherited
        // ComponentStrongholdLeftTurn.func_35045_a, which builds a LeftTurn instance.
        obj = ComponentStrongholdLeftTurn::func_35045_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdRoomCrossing::pieceClassTag)
    {
        obj = ComponentStrongholdRoomCrossing::func_35059_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdStairsStraight::pieceClassTag)
    {
        obj = ComponentStrongholdStairsStraight::func_35053_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdStairs::pieceClassTag)
    {
        obj = ComponentStrongholdStairs::getStrongholdStairsComponent(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdCrossing::pieceClassTag)
    {
        obj = ComponentStrongholdCrossing::func_35039_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdChestCorridor::pieceClassTag)
    {
        obj = ComponentStrongholdChestCorridor::func_40010_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdLibrary::pieceClassTag)
    {
        obj = ComponentStrongholdLibrary::func_35055_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentStrongholdPortalRoom::pieceClassTag)
    {
        obj = ComponentStrongholdPortalRoom::func_40014_a(list, random, i, j, k, l, i1);
    }
    return obj;
}

ComponentStronghold* func_35847_b(ComponentStrongholdStairs2* var0, std::vector<StructureComponent*>& var1, RevisionEngine::util::Random& var2, int var3, int var4, int var5, int var6, int var7)
{
    if (!canAddStructurePieces())
    {
        return nullptr;
    }
    else
    {
        if (field_40752_d != nullptr)
        {
            ComponentStronghold* var8 = getStrongholdComponentFromWeightedPiece(field_40752_d, var1, var2, var3, var4, var5, var6, var7);
            field_40752_d = nullptr;
            if (var8 != nullptr)
            {
                return var8;
            }
        }

        int var13 = 0;
        while (var13 < 5)
        {
            ++var13;
            int var9 = var2.nextInt(totalWeight);
            for (auto* var11 : structurePieceList)
            {
                var9 -= var11->pieceWeight;
                if (var9 < 0)
                {
                    if (!var11->canSpawnMoreStructuresOfType(var7) || var11 == var0->field_35038_a)
                    {
                        break;
                    }

                    ComponentStronghold* var12 = getStrongholdComponentFromWeightedPiece(var11->pieceClass, var1, var2, var3, var4, var5, var6, var7);
                    if (var12 != nullptr)
                    {
                        ++var11->instancesSpawned;
                        var0->field_35038_a = var11;
                        if (!var11->canSpawnMoreStructures())
                        {
                            structurePieceList.erase(std::remove(structurePieceList.begin(), structurePieceList.end(), var11), structurePieceList.end());
                        }

                        return var12;
                    }
                }
            }
        }

        StructureBoundingBox* var14 = ComponentStrongholdCorridor::func_35051_a(var1, var2, var3, var4, var5, var6);
        if (var14 != nullptr && var14->minY > 1)
        {
            return new ComponentStrongholdCorridor(var7, var2, *var14, var6);
        }
        else
        {
            return nullptr;
        }
    }
}

StructureComponent* func_35848_c(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    if (i1 > 50)
    {
        return nullptr;
    }
    if (std::abs(i - componentstrongholdstairs2->getBoundingBox().minX) > 112 || std::abs(k - componentstrongholdstairs2->getBoundingBox().minZ) > 112)
    {
        return nullptr;
    }
    ComponentStronghold* componentstronghold = func_35847_b(componentstrongholdstairs2, list, random, i, j, k, l, i1 + 1);
    if (componentstronghold != nullptr)
    {
        list.push_back(componentstronghold);
        componentstrongholdstairs2->field_35037_b.push_back(componentstronghold);
    }
    return componentstronghold;
}

} // namespace

void StructureStrongholdPieces::prepareStructurePieces()
{
    ensureStrongholdPiecesInitialized();
    structurePieceList.clear();
    for (auto* structurestrongholdpieceweight : pieceWeightArray)
    {
        structurestrongholdpieceweight->instancesSpawned = 0;
        structurePieceList.push_back(structurestrongholdpieceweight);
    }

    field_40752_d = nullptr;
}

StructureComponent* StructureStrongholdPieces::func_35850_a(ComponentStrongholdStairs2* componentstrongholdstairs2, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    return func_35848_c(componentstrongholdstairs2, list, random, i, j, k, l, i1);
}

const void* StructureStrongholdPieces::func_40751_a(const void* class1)
{
    return field_40752_d = class1;
}

StructureStrongholdStones* StructureStrongholdPieces::getStrongholdStones()
{
    ensureStrongholdPiecesInitialized();
    return field_35854_d;
}

} // namespace RevisionEngine
