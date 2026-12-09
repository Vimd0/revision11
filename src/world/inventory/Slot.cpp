#include "world/inventory/Slot.h"
#include "world/inventory/IInventory.h"
#include "world/item/ItemStack.h"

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

void Slot::onSlotChange(ItemStack* itemstack, ItemStack* itemstack1)
{
    if (itemstack != nullptr && itemstack1 != nullptr && itemstack->itemID == itemstack1->itemID)
    {
        const int i = itemstack1->stackSize - itemstack->stackSize;

        if (i > 0)
        {
            onCrafting(itemstack, i);
        }
    }
}

void Slot::onCrafting(ItemStack* itemstack, int i)
{
    (void)itemstack;
    (void)i;
}

void Slot::onCrafting(ItemStack* itemstack)
{
    (void)itemstack;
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
