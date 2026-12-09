#include "world/item/ItemSign.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntitySign.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

ItemSign::ItemSign(int i) : Item(i)
{
    maxStackSize = 1;
}

bool ItemSign::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (l == 0)
    {
        return false;
    }
    if (!world->getBlockMaterial(i, j, k)->isSolid())
    {
        return false;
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
    if (!Block::signPost->canPlaceBlockAt(world, i, j, k))
    {
        return false;
    }
    if (l == 1)
    {
        int i1 = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(((entityplayer->rotationYaw + 180.0f) * 16.0f) / 360.0f) + 0.5) & 0xf;
        world->setBlockAndMetadataWithNotify(i, j, k, Block::signPost->blockID, i1);
    }
    else
    {
        world->setBlockAndMetadataWithNotify(i, j, k, Block::signWall->blockID, l);
    }
    itemstack->stackSize--;
    TileEntitySign* tileentitysign = static_cast<TileEntitySign*>(world->getBlockTileEntity(i, j, k));
    if (tileentitysign != nullptr)
    {
        entityplayer->displayGUIEditSign(tileentitysign);
    }
    return true;
}

} // namespace RevisionEngine
