#include "item/ItemEnderPearl.h"

#include "entity/EntityEnderPearl.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "entity/PlayerCapabilities.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemEnderPearl::ItemEnderPearl(int i) : Item(i)
{
    maxStackSize = 16;
}

ItemStack* ItemEnderPearl::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (!entityplayer->capabilities->depleteBuckets && entityplayer->ridingEntity != nullptr)
    {
        return itemstack;
    }
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
    if (!world->multiplayerWorld)
    {
        world->spawnEntityInWorld(new EntityEnderPearl(world, entityplayer));
    }
    return itemstack;
}

} // namespace RevisionEngine
