#include "world/item/ItemLilyPad.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/phys/EnumMovingObjectType.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/phys/MovingObjectPosition.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/level/World.h"
#include "util/MovingObjectPosition.h"

namespace RevisionEngine
{

ItemLilyPad::ItemLilyPad(int i) : ItemColored(i, false)
{
}

int ItemLilyPad::getColorFromDamage(int i, int j)
{
    (void)j;
    return Block::waterlily->getRenderColor(i);
}

ItemStack* ItemLilyPad::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    RevisionEngine::util::MovingObjectPosition* movingobjectposition = func_40402_a(world, entityplayer, true);
    if (movingobjectposition == nullptr)
    {
        return itemstack;
    }
    if (movingobjectposition->typeOfHit == RevisionEngine::util::MovingObjectType::Tile)
    {
        int i = movingobjectposition->blockX;
        int j = movingobjectposition->blockY;
        int k = movingobjectposition->blockZ;
        if (!world->canMineBlock(entityplayer, i, j, k))
        {
            return itemstack;
        }
        if (!entityplayer->canPlayerEdit(i, j, k))
        {
            return itemstack;
        }
        if (world->getBlockMaterial(i, j, k) == Material::water && world->getBlockMetadata(i, j, k) == 0 && world->isAirBlock(i, j + 1, k))
        {
            world->setBlockWithNotify(i, j + 1, k, Block::waterlily->blockID);
            if (!entityplayer->capabilities->depleteBuckets)
            {
                itemstack->stackSize--;
            }
        }
    }
    return itemstack;
}

} // namespace RevisionEngine
