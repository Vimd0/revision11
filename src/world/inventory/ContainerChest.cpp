#include "world/inventory/ContainerChest.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/IInventory.h"
#include "world/inventory/ICrafting.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"

namespace RevisionEngine
{

ContainerChest::ContainerChest(IInventory* iinventory, IInventory* iinventory1) : lowerChestInventory(iinventory1), numRows(iinventory1->getSizeInventory() / 9), chestClosed(false)
{
    iinventory1->openChest();
    int i = (numRows - 4) * 18;
    for (int j = 0; j < numRows; j++)
    {
        for (int i1 = 0; i1 < 9; i1++)
        {
            addSlot(new Slot(iinventory1, i1 + j * 9, 8 + i1 * 18, 18 + j * 18));
        }
    }
    for (int k = 0; k < 3; k++)
    {
        for (int j1 = 0; j1 < 9; j1++)
        {
            addSlot(new Slot(iinventory, j1 + k * 9 + 9, 8 + j1 * 18, 103 + k * 18 + i));
        }
    }
    for (int l = 0; l < 9; l++)
    {
        addSlot(new Slot(iinventory, l, 8 + l * 18, 161 + i));
    }
}

bool ContainerChest::canInteractWith(EntityPlayer* entityplayer)
{
    return lowerChestInventory->isUseableByPlayer(entityplayer);
}

ItemStack* ContainerChest::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];
    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();
        if (i < numRows * 9)
        {
            if (!mergeItemStack(itemstack1, numRows * 9, static_cast<int>(inventorySlots.size()), true))
                return nullptr;
        }
        else if (!mergeItemStack(itemstack1, 0, numRows * 9, false))
        {
            return nullptr;
        }
        if (itemstack1->stackSize == 0)
        {
            slot->putStack(nullptr);
        }
        else
        {
            slot->onSlotChanged();
        }
    }
    return itemstack;
}

ContainerChest::~ContainerChest()
{
    if (!chestClosed && lowerChestInventory != nullptr)
    {
        chestClosed = true;
        lowerChestInventory->closeChest();
    }
}

void ContainerChest::onCraftGuiClosed(EntityPlayer* entityplayer)
{
    Container::onCraftGuiClosed(entityplayer);
    if (!chestClosed && lowerChestInventory != nullptr)
    {
        chestClosed = true;
        lowerChestInventory->closeChest();
    }
}

} // namespace RevisionEngine
