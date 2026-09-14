#include "inventory/SlotBrewingStandIngredient.h"

#include "item/Item.h"
#include "item/ItemStack.h"

namespace RevisionEngine
{

SlotBrewingStandIngredient::SlotBrewingStandIngredient(IInventory* inventory, int index, int x, int y) : Slot(inventory, index, x, y)
{
}

bool SlotBrewingStandIngredient::isItemValid(ItemStack* itemstack)
{
    return itemstack != nullptr && Item::itemsList[itemstack->getItem()->shiftedIndex]->isValidBrewingIngredient();
}

int SlotBrewingStandIngredient::getSlotStackLimit()
{
    return 64;
}

} // namespace RevisionEngine

