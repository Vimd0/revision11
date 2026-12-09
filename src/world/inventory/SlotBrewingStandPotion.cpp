#include "world/inventory/SlotBrewingStandPotion.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

SlotBrewingStandPotion::SlotBrewingStandPotion(EntityPlayer* player, IInventory* inventory, int index, int x, int y) : Slot(inventory, index, x, y), thePlayer(player)
{
}

bool SlotBrewingStandPotion::isItemValid(ItemStack* itemstack)
{
    return itemstack != nullptr && (itemstack->getItem()->shiftedIndex == Item::potion->shiftedIndex || itemstack->getItem()->shiftedIndex == Item::glassBottle->shiftedIndex);
}

bool SlotBrewingStandPotion::canHoldPotion(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return false;
    }
    return itemstack->getItem()->shiftedIndex == Item::potion->shiftedIndex || itemstack->getItem()->shiftedIndex == Item::glassBottle->shiftedIndex;
}

int SlotBrewingStandPotion::getSlotStackLimit()
{
    return 1;
}

void SlotBrewingStandPotion::onPickupFromSlot(ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return;
    }

    if (itemstack->getItem()->shiftedIndex == Item::potion->shiftedIndex &&
        itemstack->getItemDamage() > 0)
    {
        thePlayer->addStat(static_cast<StatBase*>(AchievementList::potion), 1);
    }

    Slot::onPickupFromSlot(itemstack);
}

} // namespace RevisionEngine

