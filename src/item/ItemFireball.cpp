#include "item/ItemFireball.h"

#include "block/Block.h"
#include "block/BlockFire.h"
#include "entity/EntityPlayer.h"
#include "entity/PlayerCapabilities.h"
#include "item/ItemStack.h"
#include "util/Random.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemFireball::ItemFireball(int i) : Item(i)
{
}

bool ItemFireball::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    if (l == 0)
    {
        j--;
    }
    if (l == 1)
    {
        j++;
    }
    if (l == 2)
    {
        k--;
    }
    if (l == 3)
    {
        k++;
    }
    if (l == 4)
    {
        i--;
    }
    if (l == 5)
    {
        i++;
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    if (i1 == 0)
    {
        world->playSoundEffect(static_cast<double>(i) + 0.5, static_cast<double>(j) + 0.5, static_cast<double>(k) + 0.5, "fire.ignite", 1.0f, Item::itemRand.nextFloat() * 0.4f + 0.8f);
        world->setBlockWithNotify(i, j, k, Block::fire->blockID);
    }
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    return true;
}

} // namespace RevisionEngine
