#include "world/level/levelgen/structure/StructureComponent.h"

#include <algorithm>

#include "world/level/block/Block.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/item/Item.h"
#include "world/item/ItemDoor.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/levelgen/structure/StructurePieceBlockSelector.h"
#include "world/level/levelgen/structure/StructurePieceTreasure.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "util/weighted/WeightedRandom.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureComponent::StructureComponent(int i) : boundingBox(), coordBaseMode(-1), componentType(i)
{
}

StructureComponent::~StructureComponent()
{
}

void StructureComponent::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    (void)structurecomponent;
    (void)list;
    (void)random;
}

StructureBoundingBox& StructureComponent::getBoundingBox()
{
    return boundingBox;
}

const StructureBoundingBox& StructureComponent::getBoundingBox() const
{
    return boundingBox;
}

int StructureComponent::getComponentType() const
{
    return componentType;
}

StructureComponent* StructureComponent::getIntersectingStructureComponent(std::vector<StructureComponent*>& list, StructureBoundingBox structureboundingbox)
{
    for (auto& structurecomponent : list)
    {
        if (structurecomponent->getBoundingBox().intersectsWith(structureboundingbox))
        {
            return structurecomponent;
        }
    }
    return nullptr;
}

ChunkPosition StructureComponent::func_40008_a_() const
{
    return ChunkPosition(boundingBox.func_40597_e(), boundingBox.func_40596_f(), boundingBox.func_40598_g());
}

bool StructureComponent::isLiquidInStructureBoundingBox(World* world, StructureBoundingBox structureboundingbox)
{
    int i = std::max(boundingBox.minX - 1, structureboundingbox.minX);
    int j = std::max(boundingBox.minY - 1, structureboundingbox.minY);
    int k = std::max(boundingBox.minZ - 1, structureboundingbox.minZ);
    int l = std::min(boundingBox.maxX + 1, structureboundingbox.maxX);
    int i1 = std::min(boundingBox.maxY + 1, structureboundingbox.maxY);
    int j1 = std::min(boundingBox.maxZ + 1, structureboundingbox.maxZ);
    for (int k1 = i; k1 <= l; k1++)
    {
        for (int j2 = k; j2 <= j1; j2++)
        {
            int i3 = world->getBlockId(k1, j, j2);
            if (i3 > 0 && Block::blocksList[static_cast<std::size_t>(i3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
            i3 = world->getBlockId(k1, i1, j2);
            if (i3 > 0 && Block::blocksList[static_cast<std::size_t>(i3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
        }
    }

    for (int l1 = i; l1 <= l; l1++)
    {
        for (int k2 = j; k2 <= i1; k2++)
        {
            int j3 = world->getBlockId(l1, k2, k);
            if (j3 > 0 && Block::blocksList[static_cast<std::size_t>(j3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
            j3 = world->getBlockId(l1, k2, j1);
            if (j3 > 0 && Block::blocksList[static_cast<std::size_t>(j3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
        }
    }

    for (int i2 = k; i2 <= j1; i2++)
    {
        for (int l2 = j; l2 <= i1; l2++)
        {
            int k3 = world->getBlockId(i, l2, i2);
            if (k3 > 0 && Block::blocksList[static_cast<std::size_t>(k3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
            k3 = world->getBlockId(l, l2, i2);
            if (k3 > 0 && Block::blocksList[static_cast<std::size_t>(k3)]->blockMaterial->getIsLiquid())
            {
                return true;
            }
        }
    }

    return false;
}

int StructureComponent::getXWithOffset(int i, int j)
{
    switch (coordBaseMode)
    {
        case 0:
        case 2:
            return boundingBox.minX + i;
        case 1:
            return boundingBox.maxX - j;
        case 3:
            return boundingBox.minX + j;
    }
    return i;
}

int StructureComponent::getYWithOffset(int i)
{
    if (coordBaseMode == -1)
    {
        return i;
    }
    else
    {
        return i + boundingBox.minY;
    }
}

int StructureComponent::getZWithOffset(int i, int j)
{
    switch (coordBaseMode)
    {
        case 2:
            return boundingBox.maxZ - j;
        case 0:
            return boundingBox.minZ + j;
        case 1:
        case 3:
            return boundingBox.minZ + i;
    }
    return j;
}

int StructureComponent::getMetadataWithOffset(int i, int j)
{
    if (i == Block::rail->blockID)
    {
        if (coordBaseMode == 1 || coordBaseMode == 3)
        {
            return j != 1 ? 1 : 0;
        }
    }
    else if (i == Block::doorWood->blockID || i == Block::doorSteel->blockID)
    {
        if (coordBaseMode == 0)
        {
            if (j == 0)
            {
                return 2;
            }
            if (j == 2)
            {
                return 0;
            }
        }
        else
        {
            if (coordBaseMode == 1)
            {
                return j + 1 & 3;
            }
            if (coordBaseMode == 3)
            {
                return j + 3 & 3;
            }
        }
    }
    else if (i == Block::stairCompactCobblestone->blockID || i == Block::stairCompactPlanks->blockID || i == Block::stairsNetherBrick->blockID || i == Block::stairsStoneBrickSmooth->blockID || i == Block::stairsSandStone->blockID || i == Block::stairsWoodSpruce->blockID || i == Block::stairsWoodBirch->blockID)
    {
        if (coordBaseMode == 0)
        {
            if (j == 2)
            {
                return 3;
            }
            if (j == 3)
            {
                return 2;
            }
        }
        else if (coordBaseMode == 1)
        {
            if (j == 0)
            {
                return 2;
            }
            if (j == 1)
            {
                return 3;
            }
            if (j == 2)
            {
                return 0;
            }
            if (j == 3)
            {
                return 1;
            }
        }
        else if (coordBaseMode == 3)
        {
            if (j == 0)
            {
                return 2;
            }
            if (j == 1)
            {
                return 3;
            }
            if (j == 2)
            {
                return 1;
            }
            if (j == 3)
            {
                return 0;
            }
        }
    }
    else if (i == Block::ladder->blockID)
    {
        if (coordBaseMode == 0)
        {
            if (j == 2)
            {
                return 3;
            }
            if (j == 3)
            {
                return 2;
            }
        }
        else if (coordBaseMode == 1)
        {
            if (j == 2)
            {
                return 4;
            }
            if (j == 3)
            {
                return 5;
            }
            if (j == 4)
            {
                return 2;
            }
            if (j == 5)
            {
                return 3;
            }
        }
        else if (coordBaseMode == 3)
        {
            if (j == 2)
            {
                return 5;
            }
            if (j == 3)
            {
                return 4;
            }
            if (j == 4)
            {
                return 2;
            }
            if (j == 5)
            {
                return 3;
            }
        }
    }
    else if (i == Block::button->blockID)
    {
        if (coordBaseMode == 0)
        {
            if (j == 3)
            {
                return 4;
            }
            if (j == 4)
            {
                return 3;
            }
        }
        else if (coordBaseMode == 1)
        {
            if (j == 3)
            {
                return 1;
            }
            if (j == 4)
            {
                return 2;
            }
            if (j == 2)
            {
                return 3;
            }
            if (j == 1)
            {
                return 4;
            }
        }
        else if (coordBaseMode == 3)
        {
            if (j == 3)
            {
                return 2;
            }
            if (j == 4)
            {
                return 1;
            }
            if (j == 2)
            {
                return 3;
            }
            if (j == 1)
            {
                return 4;
            }
        }
    }
    return j;
}

void StructureComponent::placeBlockAtCurrentPosition(World* world, int i, int j, int k, int l, int i1, StructureBoundingBox structureboundingbox)
{
    int j1 = getXWithOffset(k, i1);
    int k1 = getYWithOffset(l);
    int l1 = getZWithOffset(k, i1);
    if (!structureboundingbox.isVecInside(j1, k1, l1))
    {
        return;
    }
    else
    {
        world->setBlockAndMetadata(j1, k1, l1, i, j);
        return;
    }
}

int StructureComponent::getBlockIdAtCurrentPosition(World* world, int i, int j, int k, StructureBoundingBox structureboundingbox)
{
    int l = getXWithOffset(i, k);
    int i1 = getYWithOffset(j);
    int j1 = getZWithOffset(i, k);
    if (!structureboundingbox.isVecInside(l, i1, j1))
    {
        return 0;
    }
    else
    {
        return world->getBlockId(l, i1, j1);
    }
}

void StructureComponent::fillWithBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, int k1, int l1, bool flag)
{
    for (int i2 = j; i2 <= i1; i2++)
    {
        for (int j2 = i; j2 <= l; j2++)
        {
            for (int k2 = k; k2 <= j1; k2++)
            {
                if (flag && getBlockIdAtCurrentPosition(world, j2, i2, k2, structureboundingbox) == 0)
                {
                    continue;
                }
                if (i2 == j || i2 == i1 || j2 == i || j2 == l || k2 == k || k2 == j1)
                {
                    placeBlockAtCurrentPosition(world, k1, 0, j2, i2, k2, structureboundingbox);
                }
                else
                {
                    placeBlockAtCurrentPosition(world, l1, 0, j2, i2, k2, structureboundingbox);
                }
            }
        }
    }
}

void StructureComponent::fillWithRandomizedBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, bool flag, RevisionEngine::util::Random& random, StructurePieceBlockSelector* structurepieceblockselector)
{
    for (int k1 = j; k1 <= i1; k1++)
    {
        for (int l1 = i; l1 <= l; l1++)
        {
            for (int i2 = k; i2 <= j1; i2++)
            {
                if (!flag || getBlockIdAtCurrentPosition(world, l1, k1, i2, structureboundingbox) != 0)
                {
                    structurepieceblockselector->selectBlocks(random, l1, k1, i2, k1 == j || k1 == i1 || l1 == i || l1 == l || i2 == k || i2 == j1);
                    placeBlockAtCurrentPosition(world, structurepieceblockselector->getSelectedBlockId(), structurepieceblockselector->getSelectedBlockMetaData(), l1, k1, i2, structureboundingbox);
                }
            }
        }
    }
}

void StructureComponent::randomlyFillWithBlocks(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, float f, int i, int j, int k, int l, int i1, int j1, int k1, int l1, bool flag)
{
    for (int i2 = j; i2 <= i1; i2++)
    {
        for (int j2 = i; j2 <= l; j2++)
        {
            for (int k2 = k; k2 <= j1; k2++)
            {
                if (random.nextFloat() > f || flag && getBlockIdAtCurrentPosition(world, j2, i2, k2, structureboundingbox) == 0)
                {
                    continue;
                }
                if (i2 == j || i2 == i1 || j2 == i || j2 == l || k2 == k || k2 == j1)
                {
                    placeBlockAtCurrentPosition(world, k1, 0, j2, i2, k2, structureboundingbox);
                }
                else
                {
                    placeBlockAtCurrentPosition(world, l1, 0, j2, i2, k2, structureboundingbox);
                }
            }
        }
    }
}

void StructureComponent::randomlyPlaceBlock(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, float f, int i, int j, int k, int l, int i1)
{
    if (random.nextFloat() < f)
    {
        placeBlockAtCurrentPosition(world, l, i1, i, j, k, structureboundingbox);
    }
}

void StructureComponent::randomlyRareFillWithBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, int k1, bool flag)
{
    float f = (float)((l - i) + 1);
    float f1 = (float)((i1 - j) + 1);
    float f2 = (float)((j1 - k) + 1);
    float f3 = (float)i + f / 2.0f;
    float f4 = (float)k + f2 / 2.0f;
    for (int l1 = j; l1 <= i1; l1++)
    {
        float f5 = (float)(l1 - j) / f1;
        for (int i2 = i; i2 <= l; i2++)
        {
            float f6 = ((float)i2 - f3) / (f * 0.5f);
            for (int j2 = k; j2 <= j1; j2++)
            {
                float f7 = ((float)j2 - f4) / (f2 * 0.5f);
                if (flag && getBlockIdAtCurrentPosition(world, i2, l1, j2, structureboundingbox) == 0)
                {
                    continue;
                }
                float f8 = f6 * f6 + f5 * f5 + f7 * f7;
                if (f8 <= 1.05f)
                {
                    placeBlockAtCurrentPosition(world, k1, 0, i2, l1, j2, structureboundingbox);
                }
            }
        }
    }
}

void StructureComponent::clearCurrentPositionBlocksUpwards(World* world, int i, int j, int k, StructureBoundingBox structureboundingbox)
{
    int l = getXWithOffset(i, k);
    int i1 = getYWithOffset(j);
    int j1 = getZWithOffset(i, k);
    if (!structureboundingbox.isVecInside(l, i1, j1))
    {
        return;
    }
    for (; !world->isAirBlock(l, i1, j1) && i1 < world->worldMaxY; i1++)
    {
        world->setBlockAndMetadata(l, i1, j1, 0, 0);
    }
}

void StructureComponent::fillCurrentPositionBlocksDownwards(World* world, int i, int j, int k, int l, int i1, StructureBoundingBox structureboundingbox)
{
    int j1 = getXWithOffset(k, i1);
    int k1 = getYWithOffset(l);
    int l1 = getZWithOffset(k, i1);
    if (!structureboundingbox.isVecInside(j1, k1, l1))
    {
        return;
    }
    for (; (world->isAirBlock(j1, k1, l1) || world->getBlockMaterial(j1, k1, l1)->getIsLiquid()) && k1 > 1; k1--)
    {
        world->setBlockAndMetadata(j1, k1, l1, i, j);
    }
}

void StructureComponent::createTreasureChestAtCurrentPosition(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, int i, int j, int k, std::vector<StructurePieceTreasure*>& astructurepiecetreasure, int l)
{
    int i1 = getXWithOffset(i, k);
    int j1 = getYWithOffset(j);
    int k1 = getZWithOffset(i, k);
    if (structureboundingbox.isVecInside(i1, j1, k1) && world->getBlockId(i1, j1, k1) != Block::chest->blockID)
    {
        world->setBlockWithNotify(i1, j1, k1, Block::chest->blockID);
        TileEntityChest* tileentitychest = static_cast<TileEntityChest*>(world->getBlockTileEntity(i1, j1, k1));
        if (tileentitychest != nullptr)
        {
            fillTreasureChestWithLoot(random, astructurepiecetreasure, tileentitychest, l);
        }
    }
}

void StructureComponent::fillTreasureChestWithLoot(RevisionEngine::util::Random& random, std::vector<StructurePieceTreasure*>& astructurepiecetreasure, TileEntityChest* tileentitychest, int i)
{
    std::vector<WeightedRandomChoice*> weightedChoices;
    weightedChoices.reserve(astructurepiecetreasure.size());
    for (auto* structurepiecetreasure : astructurepiecetreasure)
    {
        weightedChoices.push_back(structurepiecetreasure);
    }
    for (int j = 0; j < i; j++)
    {
        StructurePieceTreasure* structurepiecetreasure = static_cast<StructurePieceTreasure*>(WeightedRandom::chooseOne(random, weightedChoices));
        int k = structurepiecetreasure->minItemStack + random.nextInt((structurepiecetreasure->maxItemStack - structurepiecetreasure->minItemStack) + 1);
        if (Item::itemsList[static_cast<std::size_t>(structurepiecetreasure->itemID)]->getItemStackLimit() >= k)
        {
            tileentitychest->setInventorySlotContents(random.nextInt(tileentitychest->getSizeInventory()), new ItemStack(structurepiecetreasure->itemID, k, structurepiecetreasure->itemMetadata));
            continue;
        }
        for (int l = 0; l < k; l++)
        {
            tileentitychest->setInventorySlotContents(random.nextInt(tileentitychest->getSizeInventory()), new ItemStack(structurepiecetreasure->itemID, 1, structurepiecetreasure->itemMetadata));
        }
    }
}

void StructureComponent::placeDoorAtCurrentPosition(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    (void)random;
    int i1 = getXWithOffset(i, k);
    int j1 = getYWithOffset(j);
    int k1 = getZWithOffset(i, k);
    if (structureboundingbox.isVecInside(i1, j1, k1))
    {
        ItemDoor::placeDoorBlock(world, i1, j1, k1, l, Block::doorWood);
    }
}

} // namespace RevisionEngine
