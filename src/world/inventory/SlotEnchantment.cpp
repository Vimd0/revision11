#include "world/inventory/SlotEnchantment.h"

namespace RevisionEngine
{

SlotEnchantment::SlotEnchantment(ContainerEnchantment* container, IInventory* inventory, int index, int x, int y) : Slot(inventory, index, x, y)
{
    (void)container;
}

bool SlotEnchantment::isItemValid(ItemStack* itemstack)
{
    (void)itemstack;
    return true;
}

} // namespace RevisionEngine
