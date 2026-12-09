#include "world/item/ItemCamera.h"

#include "world/entity/item/EntityCamera.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemCamera::ItemCamera(int i) : Item(i)
{
    maxStackSize = 1;
}

ItemStack* ItemCamera::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    // Refuse to run on the client of a multiplayer level: the tripod is
    // server state and a client-side spawn would desync entity ids.
    if (itemstack == nullptr || world == nullptr || entityplayer == nullptr || world->multiplayerWorld)
    {
        return itemstack;
    }
    EntityCamera* entityCamera = new EntityCamera(world, entityplayer);
    if (!world->spawnEntityInWorld(entityCamera))
    {
        delete entityCamera;
    }
    return itemstack;
}

} // namespace RevisionEngine
