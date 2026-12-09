#include "world/item/ItemBucket.h"

#include "world/level/block/Block.h"
#include "world/level/material/Material.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

namespace RevisionEngine
{

namespace
{
void replaceHeldBucket(ItemStack* itemstack, Item* item)
{
    if (itemstack == nullptr || item == nullptr)
    {
        return;
    }
    itemstack->itemID = item->shiftedIndex;
    itemstack->stackSize = 1;
    itemstack->setItemDamage(0);
}

} // namespace

ItemBucket::ItemBucket(int i, int j) : Item(i), isFull(j)
{
    maxStackSize = 1;
}

bool ItemBucket::isLiquidClipItem() const
{
    return isFull == 0;
}

bool ItemBucket::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (itemstack == nullptr || entityplayer == nullptr || world == nullptr ||
        entityplayer->capabilities == nullptr)
    {
        return false;
    }
    if (!world->canMineBlock(entityplayer, i, j, k))
    {
        return false;
    }

    if (isFull == 0)
    {
        // Empty bucket: collect only a source block at the exact block the
        // player touched. Flowing liquid and non-source metadata stay put.
        if (!entityplayer->canPlayerEdit(i, j, k))
        {
            return false;
        }
        if (world->getBlockMetadata(i, j, k) != 0)
        {
            return false;
        }
        Material* material = world->getBlockMaterial(i, j, k);
        if (material == Material::water)
        {
            world->setBlockWithNotify(i, j, k, 0);
            if (!entityplayer->capabilities->depleteBuckets)
            {
                replaceHeldBucket(itemstack, Item::bucketWater);
            }
            return true;
        }
        if (material == Material::lava)
        {
            world->setBlockWithNotify(i, j, k, 0);
            if (!entityplayer->capabilities->depleteBuckets)
            {
                replaceHeldBucket(itemstack, Item::bucketLava);
            }
            return true;
        }
        return false;
    }

    if (isFull < 0)
    {
        return false;
    }

    // Full bucket: use the touched block and face directly. No center
    // raycast is involved, so a touch on a side of the target places there.
    switch (l)
    {
        case 0: --j; break;
        case 1: ++j; break;
        case 2: --k; break;
        case 3: ++k; break;
        case 4: --i; break;
        case 5: ++i; break;
        default: return false;
    }

    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    Material* destination = world->getBlockMaterial(i, j, k);
    if (!world->isAirBlock(i, j, k) && destination != nullptr && destination->isSolid())
    {
        return false;
    }

    if (world->worldProvider != nullptr && world->worldProvider->isHellWorld &&
        isFull == Block::waterMoving->blockID)
    {
        const double soundX = entityplayer->posX + 0.5;
        const double soundY = entityplayer->posY + 0.5;
        const double soundZ = entityplayer->posZ + 0.5;
        world->playSoundEffect(soundX, soundY, soundZ, "random.fizz", 0.5f, 2.6f + (world->rand->nextFloat() - world->rand->nextFloat()) * 0.8f);
        for (int particle = 0; particle < 8; ++particle)
        {
            world->spawnParticle("largesmoke",
                static_cast<double>(i) + static_cast<double>(world->rand->nextFloat()),
                static_cast<double>(j) + static_cast<double>(world->rand->nextFloat()),
                static_cast<double>(k) + static_cast<double>(world->rand->nextFloat()),
                0.0, 0.0, 0.0);
        }
    }
    else
    {
        world->setBlockAndMetadataWithNotify(i, j, k, isFull, 0);
    }

    if (!entityplayer->capabilities->depleteBuckets)
    {
        replaceHeldBucket(itemstack, Item::bucketEmpty);
    }
    return true;
}

} // namespace RevisionEngine
