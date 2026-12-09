#include "world/inventory/InventoryCrafting.h"

#include "world/inventory/Container.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

InventoryCrafting::InventoryCrafting(Container* container, int i, int j) : stackList(static_cast<std::size_t>(i * j), nullptr), eventHandler(container), inventoryWidth(i)
{
}

int InventoryCrafting::getSizeInventory()
{
    return static_cast<int>(stackList.size());
}

ItemStack* InventoryCrafting::getStackInSlot(int i)
{
    if (i >= getSizeInventory())
    {
        return nullptr;
    }
    return stackList[static_cast<std::size_t>(i)];
}

ItemStack* InventoryCrafting::getStackInRowAndColumn(int i, int j)
{
    if (i < 0 || i >= inventoryWidth)
    {
        return nullptr;
    }
    const int k = i + j * inventoryWidth;
    return getStackInSlot(k);
}

std::string InventoryCrafting::getInvName()
{
    return "Crafting";
}

ItemStack* InventoryCrafting::decrStackSize(int i, int j)
{
    if (stackList[static_cast<std::size_t>(i)] != nullptr)
    {
        if (stackList[static_cast<std::size_t>(i)]->stackSize <= j)
        {
            ItemStack* itemstack = stackList[static_cast<std::size_t>(i)];
            stackList[static_cast<std::size_t>(i)] = nullptr;
            eventHandler->onCraftMatrixChanged(this);
            return itemstack;
        }
        ItemStack* itemstack1 = stackList[static_cast<std::size_t>(i)]->splitStack(j);
        if (stackList[static_cast<std::size_t>(i)]->stackSize == 0)
        {
            stackList[static_cast<std::size_t>(i)] = nullptr;
        }
        eventHandler->onCraftMatrixChanged(this);
        return itemstack1;
    }
    return nullptr;
}

void InventoryCrafting::setInventorySlotContents(int i, ItemStack* itemstack)
{
    stackList[static_cast<std::size_t>(i)] = itemstack;
    eventHandler->onCraftMatrixChanged(this);
}

int InventoryCrafting::getInventoryStackLimit()
{
    return 64;
}

void InventoryCrafting::onInventoryChanged()
{
}

bool InventoryCrafting::isUseableByPlayer(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return true;
}

void InventoryCrafting::openChest()
{
}

void InventoryCrafting::closeChest()
{
}

} // namespace RevisionEngine
