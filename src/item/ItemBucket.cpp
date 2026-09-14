#include "item/ItemBucket.h"

#include "block/Block.h"
#include "entity/EntityCow.h"
#include "entity/EntityPlayer.h"
#include "util/EnumMovingObjectType.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "common/MovingObjectPosition.h"
#include "entity/PlayerCapabilities.h"
#include "world/World.h"
#include "world/WorldProvider.h"
#include "util/MovingObjectPosition.h"

namespace RevisionEngine
{

ItemBucket::ItemBucket(int i, int j) : Item(i), isFull(j)
{
    maxStackSize = 1;
}

ItemStack* ItemBucket::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    float f = 1.0f;
    double d = entityplayer->prevPosX + (entityplayer->posX - entityplayer->prevPosX) * static_cast<double>(f);
    double d1 = (entityplayer->prevPosY + (entityplayer->posY - entityplayer->prevPosY) * static_cast<double>(f) + 1.6200000000000001) - static_cast<double>(entityplayer->yOffset);
    double d2 = entityplayer->prevPosZ + (entityplayer->posZ - entityplayer->prevPosZ) * static_cast<double>(f);
    bool flag = isFull == 0;
    RevisionEngine::util::MovingObjectPosition* movingobjectposition = func_40402_a(world, entityplayer, flag);
    if (movingobjectposition == nullptr)
    {
        return itemstack;
    }
    if (movingobjectposition->typeOfHit == RevisionEngine::util::MovingObjectType::Tile)
    {
        int i1 = movingobjectposition->blockX;
        int j1 = movingobjectposition->blockY;
        int k1 = movingobjectposition->blockZ;
        if (!world->canMineBlock(entityplayer, i1, j1, k1))
        {
            return itemstack;
        }
        if (isFull == 0)
        {
            if (!entityplayer->canPlayerEdit(i1, j1, k1))
            {
                return itemstack;
            }
            if (world->getBlockMaterial(i1, j1, k1) == Material::water && world->getBlockMetadata(i1, j1, k1) == 0)
            {
                world->setBlockWithNotify(i1, j1, k1, 0);
                if (entityplayer->capabilities->depleteBuckets)
                {
                    return itemstack;
                }
                else
                {
                    return new ItemStack(Item::bucketWater);
                }
            }
            if (world->getBlockMaterial(i1, j1, k1) == Material::lava && world->getBlockMetadata(i1, j1, k1) == 0)
            {
                world->setBlockWithNotify(i1, j1, k1, 0);
                if (entityplayer->capabilities->depleteBuckets)
                {
                    return itemstack;
                }
                else
                {
                    return new ItemStack(Item::bucketLava);
                }
            }
        }
        else
        {
            if (isFull < 0)
            {
                return new ItemStack(Item::bucketEmpty);
            }
            if (movingobjectposition->sideHit == 0)
            {
                j1--;
            }
            if (movingobjectposition->sideHit == 1)
            {
                j1++;
            }
            if (movingobjectposition->sideHit == 2)
            {
                k1--;
            }
            if (movingobjectposition->sideHit == 3)
            {
                k1++;
            }
            if (movingobjectposition->sideHit == 4)
            {
                i1--;
            }
            if (movingobjectposition->sideHit == 5)
            {
                i1++;
            }
            if (!entityplayer->canPlayerEdit(i1, j1, k1))
            {
                return itemstack;
            }
            if (world->isAirBlock(i1, j1, k1) || !world->getBlockMaterial(i1, j1, k1)->isSolid())
            {
                if (world->worldProvider->isHellWorld && isFull == Block::waterMoving->blockID)
                {
                    world->playSoundEffect(d + 0.5, d1 + 0.5, d2 + 0.5, "random.fizz", 0.5f, 2.6f + (world->rand->nextFloat() - world->rand->nextFloat()) * 0.8f);
                    for (int l = 0; l < 8; l++)
                    {
                        world->spawnParticle("largesmoke", static_cast<double>(i1) + static_cast<double>(world->rand->nextFloat()), static_cast<double>(j1) + static_cast<double>(world->rand->nextFloat()), static_cast<double>(k1) + static_cast<double>(world->rand->nextFloat()), 0.0, 0.0, 0.0);
                    }
                }
                else
                {
                    world->setBlockAndMetadataWithNotify(i1, j1, k1, isFull, 0);
                }
                if (entityplayer->capabilities->depleteBuckets)
                {
                    return itemstack;
                }
                else
                {
                    return new ItemStack(Item::bucketEmpty);
                }
            }
        }
    }
    else if (isFull == 0 && dynamic_cast<EntityCow*>(movingobjectposition->entityHit) != nullptr)
    {
        return new ItemStack(Item::bucketMilk);
    }
    return itemstack;
}

} // namespace RevisionEngine
