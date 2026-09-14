#include "Slot.h"
#include "IInventory.h"
#include "item/ItemStack.h"

namespace RevisionEngine
{

Slot::Slot(IInventory* iinventory, int i, int j, int k) : inventory(iinventory), slotNumber(0), xDisplayPosition(j), yDisplayPosition(k), slotIndex(i)
{
}

void Slot::onPickupFromSlot(ItemStack* itemstack)
{
    (void)itemstack;
    onSlotChanged();
}

bool Slot::isItemValid(ItemStack* itemstack)
{
    (void)itemstack;
    return true;
}

ItemStack* Slot::getStack()
{
    return inventory->getStackInSlot(slotIndex);
}

bool Slot::getHasStack()
{
    return getStack() != nullptr;
}

void Slot::putStack(ItemStack* itemstack)
{
    inventory->setInventorySlotContents(slotIndex, itemstack);
    onSlotChanged();
}

void Slot::onSlotChanged()
{
    inventory->onInventoryChanged();
}

int Slot::getSlotStackLimit()
{
    return inventory->getInventoryStackLimit();
}

int Slot::getBackgroundIconIndex()
{
    return -1;
}

bool Slot::isEnabled()
{
    return true;
}

ItemStack* Slot::decrStackSize(int i)
{
    return inventory->decrStackSize(slotIndex, i);
}

} // namespace RevisionEngine
