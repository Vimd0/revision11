#include "world/inventory/InventoryBasic.h"
#include "world/inventory/IInvBasic.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

InventoryBasic::InventoryBasic(const std::string& s, int i) : inventoryTitle(s), slotsCount(i), field_20073_d()
{
    inventoryContents = new ItemStack*[i];
    for (int k = 0; k < i; k++)
    {
        inventoryContents[k] = nullptr;
    }
}

ItemStack* InventoryBasic::getStackInSlot(int i)
{
    return inventoryContents[i];
}

ItemStack* InventoryBasic::decrStackSize(int i, int j)
{
    if (inventoryContents[i] != nullptr)
    {
        if (inventoryContents[i]->stackSize <= j)
        {
            ItemStack* itemstack = inventoryContents[i];
            inventoryContents[i] = nullptr;
            onInventoryChanged();
            return itemstack;
        }
        ItemStack* itemstack1 = inventoryContents[i]->splitStack(j);
        if (inventoryContents[i]->stackSize == 0)
        {
            inventoryContents[i] = nullptr;
        }
        onInventoryChanged();
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

void InventoryBasic::setInventorySlotContents(int i, ItemStack* itemstack)
{
    inventoryContents[i] = itemstack;
    if (itemstack != nullptr && itemstack->stackSize > getInventoryStackLimit())
    {
        itemstack->stackSize = getInventoryStackLimit();
    }
    onInventoryChanged();
}

int InventoryBasic::getSizeInventory()
{
    return slotsCount;
}

std::string InventoryBasic::getInvName()
{
    return inventoryTitle;
}

int InventoryBasic::getInventoryStackLimit()
{
    return 64;
}

void InventoryBasic::onInventoryChanged()
{
    for (size_t i = 0; i < field_20073_d.size(); i++)
    {
        field_20073_d[i]->func_20134_a(this);
    }
}

bool InventoryBasic::isUseableByPlayer(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return true;
}

void InventoryBasic::openChest()
{
}

void InventoryBasic::closeChest()
{
}

void InventoryBasic::addListener(IInvBasic* listener)
{
    field_20073_d.push_back(listener);
}

void InventoryBasic::removeListener(IInvBasic* listener)
{
    for (auto it = field_20073_d.begin(); it != field_20073_d.end(); ++it)
    {
        if (*it == listener)
        {
            field_20073_d.erase(it);
            return;
        }
    }
}

} // namespace RevisionEngine
