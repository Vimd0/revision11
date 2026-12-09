#include "world/item/ItemSeeds.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemSeeds::ItemSeeds(int i, int j, int k) : Item(i), blockType(j), plantableBlock(k)
{
}

bool ItemSeeds::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (l != 1)
    {
        return false;
    }
    if (!entityplayer->canPlayerEdit(i, j, k) || !entityplayer->canPlayerEdit(i, j + 1, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    if (i1 == plantableBlock && world->isAirBlock(i, j + 1, k))
    {
        world->setBlockWithNotify(i, j + 1, k, blockType);
        itemstack->stackSize--;
        return true;
    }
    else
    {
        return false;
    }
}

} // namespace RevisionEngine
