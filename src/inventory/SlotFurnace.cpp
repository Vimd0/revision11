#include "inventory/SlotFurnace.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"

namespace RevisionEngine
{

SlotFurnace::SlotFurnace(EntityPlayer* player, IInventory* inventory, int index, int x, int y) : Slot(inventory, index, x, y), thePlayer(player)
{
}

bool SlotFurnace::isItemValid(ItemStack* itemstack)
{
    (void)itemstack;
    return false;
}

// smelting iron and cooking fish.
void SlotFurnace::onPickupFromSlot(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return;
    }

    itemstack->onCrafting(thePlayer->worldObj, thePlayer);

    // Achievement triggers
    if (itemstack->getItem()->shiftedIndex == Item::ingotIron->shiftedIndex)
    {
        thePlayer->addStat(static_cast<StatBase*>(AchievementList::acquireIron), 1);
    }

    if (itemstack->getItem()->shiftedIndex == Item::fishCooked->shiftedIndex)
    {
        thePlayer->addStat(static_cast<StatBase*>(AchievementList::cookFish), 1);
    }

    Slot::onPickupFromSlot(itemstack);
}

} // namespace RevisionEngine

