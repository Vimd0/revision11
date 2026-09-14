#include "item/ItemMinecart.h"

#include "block/BlockRail.h"
#include "entity/EntityMinecart.h"
#include "entity/EntityPlayer.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemMinecart::ItemMinecart(int i, int j) : Item(i), minecartType(j)
{
    maxStackSize = 1;
}

bool ItemMinecart::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockId(i, j, k);
    if (BlockRail::isRailBlock(i1))
    {
        if (!world->multiplayerWorld)
        {
            world->spawnEntityInWorld(new EntityMinecart(world, static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, minecartType));
        }
        itemstack->stackSize--;
        return true;
    }
    else
    {
        return false;
    }
}

} // namespace RevisionEngine
