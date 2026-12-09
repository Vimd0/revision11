#include "world/level/block/BlockStem.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/entity/item/EntityItem.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockStem::BlockStem(int i, Block* block) : BlockFlower(i, 111), fruitType(block)
{
    setTickOnLoad(true);
    float f = 0.125f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.25f, 0.5f + f);
}

bool BlockStem::canThisPlantGrowOnThisBlockID(int i)
{
    return i == Block::tilledField->blockID;
}

void BlockStem::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    BlockFlower::updateTick(world, i, j, k, random);
    if (world->getBlockLightValue(i, j + 1, k) >= 9)
    {
        float f = func_35295_j(world, i, j, k);
        if (random.nextInt((int)(25.0f / f) + 1) == 0)
        {
            int l = world->getBlockMetadata(i, j, k);
            if (l < 7)
            {
                l++;
                world->setBlockMetadataWithNotify(i, j, k, l);
            }
            else
            {
                if (world->getBlockId(i - 1, j, k) == fruitType->blockID)
                {
                    return;
                }
                if (world->getBlockId(i + 1, j, k) == fruitType->blockID)
                {
                    return;
                }
                if (world->getBlockId(i, j, k - 1) == fruitType->blockID)
                {
                    return;
                }
                if (world->getBlockId(i, j, k + 1) == fruitType->blockID)
                {
                    return;
                }
                int i1 = random.nextInt(4);
                int j1 = i;
                int k1 = k;
                if (i1 == 0)
                {
                    j1--;
                }
                if (i1 == 1)
                {
                    j1++;
                }
                if (i1 == 2)
                {
                    k1--;
                }
                if (i1 == 3)
                {
                    k1++;
                }
                int l1 = world->getBlockId(j1, j - 1, k1);
                if (world->getBlockId(j1, j, k1) == 0 && (l1 == Block::tilledField->blockID || l1 == Block::dirt->blockID || l1 == Block::grass->blockID))
                {
                    world->setBlockWithNotify(j1, j, k1, fruitType->blockID);
                }
            }
        }
    }
}

float BlockStem::func_35295_j(World* world, int i, int j, int k)
{
    float f = 1.0f;
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    int l1 = world->getBlockId(i - 1, j, k - 1);
    int i2 = world->getBlockId(i + 1, j, k - 1);
    int j2 = world->getBlockId(i + 1, j, k + 1);
    int k2 = world->getBlockId(i - 1, j, k + 1);
    bool flag = j1 == blockID || k1 == blockID;
    bool flag1 = l == blockID || i1 == blockID;
    bool flag2 = l1 == blockID || i2 == blockID || j2 == blockID || k2 == blockID;
    for (int l2 = i - 1; l2 <= i + 1; l2++)
    {
        for (int i3 = k - 1; i3 <= k + 1; i3++)
        {
            int j3 = world->getBlockId(l2, j - 1, i3);
            float f1 = 0.0f;
            if (j3 == Block::tilledField->blockID)
            {
                f1 = 1.0f;
                if (world->getBlockMetadata(l2, j - 1, i3) > 0)
                {
                    f1 = 3.0f;
                }
            }
            if (l2 != i || i3 != k)
            {
                f1 /= 4.0f;
            }
            f += f1;
        }
    }
    if (flag2 || flag && flag1)
    {
        f /= 2.0f;
    }
    return f;
}

int BlockStem::getRenderColor(int i)
{
    int j = i * 32;
    int k = 255 - i * 8;
    int l = i * 4;
    return j << 16 | k << 8 | l;
}

int BlockStem::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    return getRenderColor(iblockaccess->getBlockMetadata(i, j, k));
}

int BlockStem::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    (void)j;
    return blockIndexInTexture;
}

void BlockStem::setBlockBoundsForItemRender()
{
    float f = 0.125f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.25f, 0.5f + f);
}

void BlockStem::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    maxY = (float)(iblockaccess->getBlockMetadata(i, j, k) * 2 + 2) / 16.0f;
    float f = 0.125f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, (float)maxY, 0.5f + f);
}

int BlockStem::getRenderType()
{
    return 19;
}

void BlockStem::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, i1);
    if (world->multiplayerWorld)
    {
        return;
    }
    Item* item = nullptr;
    if (fruitType == Block::pumpkin)
    {
        item = Item::pumpkinSeeds;
    }
    if (fruitType == Block::melon)
    {
        item = Item::melonSeeds;
    }
    for (int j1 = 0; j1 < 3; j1++)
    {
        if (world->rand->nextInt(15) <= l)
        {
            float f1 = 0.7f;
            float f2 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            float f3 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            float f4 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            EntityItem* entityitem = new EntityItem(world, (float)i + f2, (float)j + f3, (float)k + f4, new ItemStack(item));
            entityitem->delayBeforeCanPickup = 10;
            world->spawnEntityInWorld(entityitem);
        }
    }
}

int BlockStem::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return -1;
}

int BlockStem::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

void BlockStem::fertilizeStem(World* world, int i, int j, int k)
{
    world->setBlockMetadataWithNotify(i, j, k, 7);
}

int BlockStem::func_35296_f(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    if (l < 7)
    {
        return -1;
    }
    if (iblockaccess->getBlockId(i - 1, j, k) == fruitType->blockID)
    {
        return 0;
    }
    if (iblockaccess->getBlockId(i + 1, j, k) == fruitType->blockID)
    {
        return 1;
    }
    if (iblockaccess->getBlockId(i, j, k - 1) == fruitType->blockID)
    {
        return 2;
    }
    return iblockaccess->getBlockId(i, j, k + 1) != fruitType->blockID ? -1 : 3;
}

} // namespace RevisionEngine
