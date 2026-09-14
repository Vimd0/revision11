#include "item/ItemEgg.h"

#include "entity/EntityEgg.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "entity/PlayerCapabilities.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemEgg::ItemEgg(int i) : Item(i)
{
    maxStackSize = 16;
}

ItemStack* ItemEgg::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
    if (!world->multiplayerWorld)
    {
        world->spawnEntityInWorld(new EntityEgg(world, entityplayer));
    }
    return itemstack;
}

} // namespace RevisionEngine
