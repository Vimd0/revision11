#include "world/level/block/BlockCrops.h"

#include "world/level/block/Block.h"
#include "world/entity/item/EntityItem.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockCrops::BlockCrops(int i, int j) : BlockFlower(i, j)
{
    blockIndexInTexture = j;
    setTickOnLoad(true);
    float f = 0.5f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.25f, 0.5f + f);
}

bool BlockCrops::canThisPlantGrowOnThisBlockID(int i)
{
    return i == Block::tilledField->blockID;
}

void BlockCrops::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    BlockFlower::updateTick(world, i, j, k, random);
    if (world->getBlockLightValue(i, j + 1, k) >= 9)
    {
        int l = world->getBlockMetadata(i, j, k);
        if (l < 7)
        {
            float f = getGrowthRate(world, i, j, k);
            if (random.nextInt((int)(25.0f / f) + 1) == 0)
            {
                l++;
                world->setBlockMetadataWithNotify(i, j, k, l);
            }
        }
    }
}

int BlockCrops::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (j < 0)
    {
        j = 7;
    }
    return blockIndexInTexture + j;
}

int BlockCrops::getRenderType()
{
    return 6;
}

void BlockCrops::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, 0);
    if (world->multiplayerWorld)
    {
        return;
    }
    int j1 = 3 + i1;
    for (int k1 = 0; k1 < j1; k1++)
    {
        if (world->rand->nextInt(15) <= l)
        {
            float f1 = 0.7f;
            float f2 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            float f3 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            float f4 = world->rand->nextFloat() * f1 + (1.0f - f1) * 0.5f;
            EntityItem* entityitem = new EntityItem(world, (float)i + f2, (float)j + f3, (float)k + f4, new ItemStack(Item::seeds));
            entityitem->delayBeforeCanPickup = 10;
            world->spawnEntityInWorld(entityitem);
        }
    }
}

int BlockCrops::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)random;
    (void)j;
    if (i == 7)
    {
        return Item::wheat->shiftedIndex;
    }
    else
    {
        return -1;
    }
}

int BlockCrops::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

void BlockCrops::fertilize(World* world, int i, int j, int k)
{
    world->setBlockMetadataWithNotify(i, j, k, 7);
}

float BlockCrops::getGrowthRate(World* world, int i, int j, int k)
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

} // namespace RevisionEngine
