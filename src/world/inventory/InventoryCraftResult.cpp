#include "world/inventory/InventoryCraftResult.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

InventoryCraftResult::InventoryCraftResult()
{
    stackResult[0] = nullptr;
}

int InventoryCraftResult::getSizeInventory()
{
    return 1;
}

ItemStack* InventoryCraftResult::getStackInSlot(int i)
{
    return stackResult[i];
}

ItemStack* InventoryCraftResult::decrStackSize(int i, int j)
{
    (void)j;
    if (stackResult[i] != nullptr)
    {
        ItemStack* itemstack = stackResult[i];
        stackResult[i] = nullptr;
        return itemstack;
    }
    else
    {
        return nullptr;
    }
}

void InventoryCraftResult::setInventorySlotContents(int i, ItemStack* itemstack)
{
    stackResult[i] = itemstack;
}

std::string InventoryCraftResult::getInvName()
{
    return "Result";
}

int InventoryCraftResult::getInventoryStackLimit()
{
    return 64;
}

void InventoryCraftResult::onInventoryChanged()
{
}

bool InventoryCraftResult::isUseableByPlayer(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return true;
}

void InventoryCraftResult::openChest()
{
}

void InventoryCraftResult::closeChest()
{
}

} // namespace RevisionEngine
