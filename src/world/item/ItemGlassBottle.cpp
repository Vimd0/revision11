#include "world/item/ItemGlassBottle.h"

#include "world/level/material/Material.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemGlassBottle::ItemGlassBottle(int i) : Item(i)
{
}

bool ItemGlassBottle::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    (void)l;
    if (itemstack == nullptr || entityplayer == nullptr || world == nullptr ||
        entityplayer->inventory == nullptr)
    {
        return false;
    }
    if (!world->canMineBlock(entityplayer, i, j, k) ||
        !entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    if (world->getBlockMaterial(i, j, k) != Material::water)
    {
        return false;
    }
    if (itemstack->stackSize <= 0)
    {
        return false;
    }

    // This is the same target-block path as the bucket: the clicked water
    // block is collected without a center screen raycast.
    itemstack->stackSize--;
    if (itemstack->stackSize <= 0)
    {
        itemstack->itemID = Item::potion->shiftedIndex;
        itemstack->stackSize = 1;
        itemstack->setItemDamage(0);
        return true;
    }

    if (!entityplayer->inventory->addItemStackToInventory(new ItemStack(static_cast<Item*>(Item::potion))))
    {
        entityplayer->dropPlayerItem(new ItemStack(Item::potion->shiftedIndex, 1, 0));
    }
    return true;
}

} // namespace RevisionEngine
