#include "world/item/ItemExpBottle.h"

#include "world/entity/projectile/EntityExpBottle.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemExpBottle::ItemExpBottle(int i) : Item(i)
{
}

bool ItemExpBottle::hasEffect(ItemStack*)
{
    return true;
}

ItemStack* ItemExpBottle::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
    if (!world->multiplayerWorld)
    {
        world->spawnEntityInWorld(new EntityExpBottle(world, entityplayer));
    }
    return itemstack;
}

} // namespace RevisionEngine
