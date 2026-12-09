#include "world/inventory/InventoryLargeChest.h"

namespace RevisionEngine
{

InventoryLargeChest::InventoryLargeChest(const std::string& s, IInventory* iinventory, IInventory* iinventory1) : name(s), upperChest(iinventory), lowerChest(iinventory1)
{
    if (upperChest == nullptr)
    {
        upperChest = lowerChest;
    }
    if (lowerChest == nullptr)
    {
        lowerChest = upperChest;
    }
}

int InventoryLargeChest::getSizeInventory()
{
    return upperChest->getSizeInventory() + lowerChest->getSizeInventory();
}

ItemStack* InventoryLargeChest::getStackInSlot(int i)
{
    return i >= upperChest->getSizeInventory() ? lowerChest->getStackInSlot(i - upperChest->getSizeInventory()) : upperChest->getStackInSlot(i);
}

ItemStack* InventoryLargeChest::decrStackSize(int i, int j)
{
    return i >= upperChest->getSizeInventory() ? lowerChest->decrStackSize(i - upperChest->getSizeInventory(), j) : upperChest->decrStackSize(i, j);
}

void InventoryLargeChest::setInventorySlotContents(int i, ItemStack* itemstack)
{
    if (i >= upperChest->getSizeInventory())
    {
        lowerChest->setInventorySlotContents(i - upperChest->getSizeInventory(), itemstack);
    }
    else
    {
        upperChest->setInventorySlotContents(i, itemstack);
    }
}

std::string InventoryLargeChest::getInvName()
{
    return name;
}

int InventoryLargeChest::getInventoryStackLimit()
{
    return upperChest->getInventoryStackLimit();
}

void InventoryLargeChest::onInventoryChanged()
{
    upperChest->onInventoryChanged();
    lowerChest->onInventoryChanged();
}

bool InventoryLargeChest::isUseableByPlayer(EntityPlayer* entityplayer)
{
    return upperChest->isUseableByPlayer(entityplayer) && lowerChest->isUseableByPlayer(entityplayer);
}

void InventoryLargeChest::openChest()
{
    upperChest->openChest();
    lowerChest->openChest();
}

void InventoryLargeChest::closeChest()
{
    upperChest->closeChest();
    lowerChest->closeChest();
}

} // namespace RevisionEngine
