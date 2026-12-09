#include "world/item/ItemFishingRod.h"

#include "world/entity/projectile/EntityFishHook.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemFishingRod::ItemFishingRod(int i) : Item(i)
{
    setMaxDamage(64);
    setMaxStackSize(1);
}

bool ItemFishingRod::isFull3D()
{
    return true;
}

bool ItemFishingRod::shouldRotateAroundWhenRendering()
{
    return true;
}

ItemStack* ItemFishingRod::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (entityplayer->fishEntity != nullptr)
    {
        // hook's catchFish() return value (3 for a snagged entity, 1 for a
        // caught fish, 2 when the hook was stuck in a block, 0 otherwise).
        int i = entityplayer->fishEntity->catchFish();
        itemstack->damageItem(i, entityplayer);
        entityplayer->swingItem();
    }
    else
    {
        world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
        if (!world->multiplayerWorld)
        {
            // itself into player.fishEntity.
            entityplayer->fishEntity = new EntityFishHook(world, entityplayer);
            world->spawnEntityInWorld(entityplayer->fishEntity);
        }
        entityplayer->swingItem();
    }
    return itemstack;
}

} // namespace RevisionEngine

