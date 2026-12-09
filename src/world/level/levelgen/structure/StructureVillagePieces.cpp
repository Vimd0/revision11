#include "world/level/levelgen/structure/StructureVillagePieces.h"

#include <algorithm>
#include <cstdlib>

#include "world/level/levelgen/structure/ComponentVillage.h"
#include "world/level/levelgen/structure/ComponentVillageChurch.h"
#include "world/level/levelgen/structure/ComponentVillageField.h"
#include "world/level/levelgen/structure/ComponentVillageField2.h"
#include "world/level/levelgen/structure/ComponentVillageHall.h"
#include "world/level/levelgen/structure/ComponentVillageHouse1.h"
#include "world/level/levelgen/structure/ComponentVillageHouse2.h"
#include "world/level/levelgen/structure/ComponentVillageHouse3.h"
#include "world/level/levelgen/structure/ComponentVillageHouse4_Garden.h"
#include "world/level/levelgen/structure/ComponentVillagePathGen.h"
#include "world/level/levelgen/structure/ComponentVillageStartPiece.h"
#include "world/level/levelgen/structure/ComponentVillageTorch.h"
#include "world/level/levelgen/structure/ComponentVillageWoodHut.h"
#include "world/level/levelgen/structure/MapGenVillage.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureVillagePieceWeight.h"
#include "world/level/WorldChunkManager.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureVillagePieces::StructureVillagePieces()
{
}

std::vector<StructureVillagePieceWeight*>* StructureVillagePieces::getStructureVillageWeightedPieceList(RevisionEngine::util::Random& random, int i)
{
    std::vector<StructureVillagePieceWeight*>* arraylist = new std::vector<StructureVillagePieceWeight*>();
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageHouse4_Garden::pieceClassTag, 4, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2 + i, 4 + i * 2)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageChurch::pieceClassTag, 20, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 0 + i, 1 + i)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageHouse1::pieceClassTag, 20, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 0 + i, 2 + i)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageWoodHut::pieceClassTag, 3, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2 + i, 5 + i * 3)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageHall::pieceClassTag, 15, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 0 + i, 2 + i)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageField::pieceClassTag, 3, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 1 + i, 4 + i)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageField2::pieceClassTag, 3, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2 + i, 4 + i * 2)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageHouse2::pieceClassTag, 15, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 0, 1 + i)));
    arraylist->push_back(new StructureVillagePieceWeight(&ComponentVillageHouse3::pieceClassTag, 8, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 0 + i, 3 + i * 2)));
    for (std::vector<StructureVillagePieceWeight*>::iterator iterator = arraylist->begin(); iterator != arraylist->end();)
    {
        if ((*iterator)->villagePiecesLimit == 0)
        {
            iterator = arraylist->erase(iterator);
        }
        else
        {
            ++iterator;
        }
    }
    return arraylist;
}

int StructureVillagePieces::getAvailablePieceWeight(std::vector<StructureVillagePieceWeight*>& arraylist)
{
    bool flag = false;
    int i = 0;
    for (auto* structurevillagepieceweight : arraylist)
    {
        if (structurevillagepieceweight->villagePiecesLimit > 0 && structurevillagepieceweight->villagePiecesSpawned < structurevillagepieceweight->villagePiecesLimit)
        {
            flag = true;
        }
        i += structurevillagepieceweight->villagePieceWeight;
    }

    return flag ? i : -1;
}

ComponentVillage* StructureVillagePieces::getVillageComponentFromWeightedPiece(StructureVillagePieceWeight* structurevillagepieceweight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    const void* class1 = structurevillagepieceweight->villagePieceClass;
    ComponentVillage* obj = nullptr;
    if (class1 == &ComponentVillageHouse4_Garden::pieceClassTag)
    {
        obj = ComponentVillageHouse4_Garden::func_35082_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageChurch::pieceClassTag)
    {
        obj = ComponentVillageChurch::func_35097_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageHouse1::pieceClassTag)
    {
        obj = ComponentVillageHouse1::func_35095_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageWoodHut::pieceClassTag)
    {
        obj = ComponentVillageWoodHut::func_35091_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageHall::pieceClassTag)
    {
        obj = ComponentVillageHall::func_35078_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageField::pieceClassTag)
    {
        obj = ComponentVillageField::func_35080_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageField2::pieceClassTag)
    {
        obj = ComponentVillageField2::func_35089_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageHouse2::pieceClassTag)
    {
        obj = ComponentVillageHouse2::func_35085_a(list, random, i, j, k, l, i1);
    }
    else if (class1 == &ComponentVillageHouse3::pieceClassTag)
    {
        obj = ComponentVillageHouse3::func_35101_a(list, random, i, j, k, l, i1);
    }
    return obj;
}

ComponentVillage* StructureVillagePieces::getNextVillageComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    int var8 = getAvailablePieceWeight(*componentvillagestartpiece->structureVillageWeightedPieceList);
    if (var8 <= 0)
    {
        return nullptr;
    }
    else
    {
        int var9 = 0;
        while (var9 < 5)
        {
            ++var9;
            int var10 = random.nextInt(var8);
            for (auto* var12 : *componentvillagestartpiece->structureVillageWeightedPieceList)
            {
                var10 -= var12->villagePieceWeight;
                if (var10 < 0)
                {
                    if (!var12->canSpawnMoreVillagePiecesOfType(i1) || var12 == componentvillagestartpiece->structVillagePieceWeight && componentvillagestartpiece->structureVillageWeightedPieceList->size() > 1)
                    {
                        break;
                    }

                    ComponentVillage* var13 = getVillageComponentFromWeightedPiece(var12, list, random, i, j, k, l, i1);
                    if (var13 != nullptr)
                    {
                        ++var12->villagePiecesSpawned;
                        componentvillagestartpiece->structVillagePieceWeight = var12;
                        if (!var12->canSpawnMoreVillagePieces())
                        {
                            componentvillagestartpiece->structureVillageWeightedPieceList->erase(std::remove(componentvillagestartpiece->structureVillageWeightedPieceList->begin(), componentvillagestartpiece->structureVillageWeightedPieceList->end(), var12), componentvillagestartpiece->structureVillageWeightedPieceList->end());
                        }

                        return var13;
                    }
                }
            }
        }

        StructureBoundingBox* var14 = ComponentVillageTorch::func_35099_a(list, random, i, j, k, l);
        if (var14 != nullptr)
        {
            return new ComponentVillageTorch(i1, random, *var14, l);
        }
        else
        {
            return nullptr;
        }
    }
}

StructureComponent* StructureVillagePieces::getNextVillageStructureComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    if (i1 > 50)
    {
        return nullptr;
    }
    if (std::abs(i - componentvillagestartpiece->getBoundingBox().minX) > 112 || std::abs(k - componentvillagestartpiece->getBoundingBox().minZ) > 112)
    {
        return nullptr;
    }
    ComponentVillage* componentvillage = getNextVillageComponent(componentvillagestartpiece, list, random, i, j, k, l, i1 + 1);
    if (componentvillage != nullptr)
    {
        int j1 = (componentvillage->getBoundingBox().minX + componentvillage->getBoundingBox().maxX) / 2;
        int k1 = (componentvillage->getBoundingBox().minZ + componentvillage->getBoundingBox().maxZ) / 2;
        int l1 = componentvillage->getBoundingBox().maxX - componentvillage->getBoundingBox().minX;
        int i2 = componentvillage->getBoundingBox().maxZ - componentvillage->getBoundingBox().minZ;
        int j2 = l1 <= i2 ? i2 : l1;
        if (componentvillagestartpiece->getWorldChunkMngr()->areBiomesViable(j1, k1, j2 / 2 + 4, MapGenVillage::villageSpawnBiomes()))
        {
            list.push_back(componentvillage);
            componentvillagestartpiece->field_35108_e.push_back(componentvillage);
            return componentvillage;
        }
    }
    return nullptr;
}

StructureComponent* StructureVillagePieces::getNextComponentVillagePath(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    if (i1 > 3 + componentvillagestartpiece->field_35109_b)
    {
        return nullptr;
    }
    if (std::abs(i - componentvillagestartpiece->getBoundingBox().minX) > 112 || std::abs(k - componentvillagestartpiece->getBoundingBox().minZ) > 112)
    {
        return nullptr;
    }
    StructureBoundingBox* structureboundingbox = ComponentVillagePathGen::func_35087_a(componentvillagestartpiece, list, random, i, j, k, l);
    if (structureboundingbox != nullptr && structureboundingbox->minY > 10)
    {
        ComponentVillagePathGen* componentvillagepathgen = new ComponentVillagePathGen(i1, random, *structureboundingbox, l);
        int j1 = (componentvillagepathgen->getBoundingBox().minX + componentvillagepathgen->getBoundingBox().maxX) / 2;
        int k1 = (componentvillagepathgen->getBoundingBox().minZ + componentvillagepathgen->getBoundingBox().maxZ) / 2;
        int l1 = componentvillagepathgen->getBoundingBox().maxX - componentvillagepathgen->getBoundingBox().minX;
        int i2 = componentvillagepathgen->getBoundingBox().maxZ - componentvillagepathgen->getBoundingBox().minZ;
        int j2 = l1 <= i2 ? i2 : l1;
        if (componentvillagestartpiece->getWorldChunkMngr()->areBiomesViable(j1, k1, j2 / 2 + 4, MapGenVillage::villageSpawnBiomes()))
        {
            list.push_back(componentvillagepathgen);
            componentvillagestartpiece->field_35106_f.push_back(componentvillagepathgen);
            return componentvillagepathgen;
        }
    }
    return nullptr;
}

StructureComponent* StructureVillagePieces::getNextStructureComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    return getNextVillageStructureComponent(componentvillagestartpiece, list, random, i, j, k, l, i1);
}

StructureComponent* StructureVillagePieces::getNextStructureComponentVillagePath(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    return getNextComponentVillagePath(componentvillagestartpiece, list, random, i, j, k, l, i1);
}

} // namespace RevisionEngine
