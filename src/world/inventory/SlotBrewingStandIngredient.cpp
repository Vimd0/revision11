#include "world/inventory/SlotBrewingStandIngredient.h"

#include "world/item/Item.h"
#include "world/item/ItemStack.h"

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

