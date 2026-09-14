#include "item/ItemLilyPad.h"

#include "block/Block.h"
#include "entity/EntityPlayer.h"
#include "util/EnumMovingObjectType.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "common/MovingObjectPosition.h"
#include "entity/PlayerCapabilities.h"
#include "world/World.h"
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
