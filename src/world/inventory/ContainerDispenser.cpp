#include "world/inventory/ContainerDispenser.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/ICrafting.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/level/block/entity/TileEntityDispenser.h"

namespace RevisionEngine
{

ContainerDispenser::ContainerDispenser(IInventory* iinventory, TileEntityDispenser* tileentitydispenser) : tileEntityDispenser(tileentitydispenser)
{
    for (int i = 0; i < 3; i++)
    {
        for (int l = 0; l < 3; l++)
        {
            addSlot(new Slot(tileentitydispenser, l + i * 3, 62 + l * 18, 17 + i * 18));
        }
    }
    for (int j = 0; j < 3; j++)
    {
        for (int i1 = 0; i1 < 9; i1++)
        {
            addSlot(new Slot(iinventory, i1 + j * 9 + 9, 8 + i1 * 18, 84 + j * 18));
        }
    }
    for (int k = 0; k < 9; k++)
    {
        addSlot(new Slot(iinventory, k, 8 + k * 18, 142));
    }
}

bool ContainerDispenser::canInteractWith(EntityPlayer* entityplayer)
{
    return tileEntityDispenser->isUseableByPlayer(entityplayer);
}

ItemStack* ContainerDispenser::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];
    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();
        if (i < 9)
        {
            if (!mergeItemStack(itemstack1, 9, 45, true)) return nullptr;
        }
        else if (!mergeItemStack(itemstack1, 0, 9, false))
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
        if (itemstack1->stackSize != itemstack->stackSize)
        {
            slot->onPickupFromSlot(itemstack1);
        }
        else
        {
            return nullptr;
        }
    }
    return itemstack;
}

} // namespace RevisionEngine
