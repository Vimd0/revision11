#include "item/ItemSeeds.h"

#include "entity/EntityPlayer.h"
#include "item/ItemStack.h"
#include "world/World.h"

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
