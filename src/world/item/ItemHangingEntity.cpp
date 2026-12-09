#include "world/item/ItemHangingEntity.h"

#include "world/Direction.h"
#include "world/entity/EntityHanging.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/EntityPainting.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemHangingEntity::ItemHangingEntity(int i, int frameType) : Item(i), hangingEntityType(frameType)
{
}

EntityHanging* ItemHangingEntity::createHangingEntity(World* world, int x, int y, int z, int dir)
{
    if (hangingEntityType == 0)
    {
        return new EntityPainting(world, x, y, z, dir);
    }
    if (hangingEntityType == 1)
    {
        return new EntityItemFrame(world, x, y, z, dir);
    }
    return nullptr;
}

bool ItemHangingEntity::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (l == 0)
    {
        return false;
    }
    if (l == 1)
    {
        return false;
    }
    int i1 = Direction::field_35869_d[l];
    EntityHanging* entityhanging = createHangingEntity(world, i, j, k, i1);
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        delete entityhanging;
        return false;
    }
    if (entityhanging != nullptr && entityhanging->onValidSurface())
    {
        if (!world->multiplayerWorld)
        {
            world->spawnEntityInWorld(entityhanging);
        }
        else
        {
            delete entityhanging;
        }
        itemstack->stackSize--;
    }
    else
    {
        delete entityhanging;
    }
    return true;
}

} // namespace RevisionEngine
