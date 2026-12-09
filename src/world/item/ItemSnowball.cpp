#include "world/item/ItemSnowball.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemSnowball::ItemSnowball(int i) : Item(i)
{
    maxStackSize = 16;
}

ItemStack* ItemSnowball::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
    if (!world->multiplayerWorld)
    {
        world->spawnEntityInWorld(new EntitySnowball(world, entityplayer));
    }
    return itemstack;
}

} // namespace RevisionEngine
