#include "item/ItemExpBottle.h"

#include "entity/EntityExpBottle.h"
#include "entity/EntityPlayer.h"
#include "entity/PlayerCapabilities.h"
#include "item/ItemStack.h"
#include "world/World.h"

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
