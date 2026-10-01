#include "item/ItemPainting.h"

#include "entity/EntityPainting.h"
#include "entity/EntityPlayer.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemPainting::ItemPainting(int i) : Item(i)
{
}

bool ItemPainting::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (l == 0)
    {
        return false;
    }
    if (l == 1)
    {
        return false;
    }
    int byte0 = 0;
    if (l == 4)
    {
        byte0 = 1;
    }
    if (l == 3)
    {
        byte0 = 2;
    }
    if (l == 5)
    {
        byte0 = 3;
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    EntityPainting* entitypainting = new EntityPainting(world, i, j, k, byte0);
    if (entitypainting->onValidSurface())
    {
        if (!world->multiplayerWorld)
        {
            world->spawnEntityInWorld(entitypainting);
        }
        itemstack->stackSize--;
    }
    return true;
}

} // namespace RevisionEngine
