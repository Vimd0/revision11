#include "item/ItemGlassBottle.h"

#include "entity/EntityPlayer.h"
#include "util/EnumMovingObjectType.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemPotion.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "common/MovingObjectPosition.h"
#include "world/World.h"
#include "util/MovingObjectPosition.h"

namespace RevisionEngine
{

ItemGlassBottle::ItemGlassBottle(int i) : Item(i)
{
}

ItemStack* ItemGlassBottle::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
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
        if (world->getBlockMaterial(i, j, k) == Material::water)
        {
            itemstack->stackSize--;
            if (itemstack->stackSize <= 0)
            {
                return new ItemStack(static_cast<Item*>(Item::potion));
            }
            if (!entityplayer->inventory->addItemStackToInventory(new ItemStack(static_cast<Item*>(Item::potion))))
            {
                entityplayer->dropPlayerItem(new ItemStack(Item::potion->shiftedIndex, 1, 0));
            }
        }
    }
    return itemstack;
}

} // namespace RevisionEngine
