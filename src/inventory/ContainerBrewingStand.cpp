#include "inventory/ContainerBrewingStand.h"
#include "entity/EntityPlayer.h"
#include "inventory/ICrafting.h"
#include "inventory/InventoryPlayer.h"
#include "item/ItemStack.h"
#include "inventory/Slot.h"
#include "inventory/SlotBrewingStandPotion.h"
#include "inventory/SlotBrewingStandIngredient.h"
#include "tileentity/TileEntityBrewingStand.h"

namespace RevisionEngine
{

ContainerBrewingStand::ContainerBrewingStand(InventoryPlayer* inventoryplayer, TileEntityBrewingStand* tileentitybrewingstand) : tileBrewingStand(tileentitybrewingstand), brewTime(0)
{
    addSlot(new SlotBrewingStandPotion(inventoryplayer->player, tileentitybrewingstand, 0, 56, 46));
    addSlot(new SlotBrewingStandPotion(inventoryplayer->player, tileentitybrewingstand, 1, 79, 53));
    addSlot(new SlotBrewingStandPotion(inventoryplayer->player, tileentitybrewingstand, 2, 102, 46));
    addSlot(new SlotBrewingStandIngredient(tileentitybrewingstand, 3, 79, 17));
    for (int i = 0; i < 3; i++)
    {
        for (int k = 0; k < 9; k++)
        {
            addSlot(new Slot(inventoryplayer, k + i * 9 + 9, 8 + k * 18, 84 + i * 18));
        }
    }
    for (int j = 0; j < 9; j++)
    {
        addSlot(new Slot(inventoryplayer, j, 8 + j * 18, 142));
    }
}

void ContainerBrewingStand::updateCraftingResults()
{
    Container::updateCraftingResults();
    for (int i = 0; i < static_cast<int>(crafters.size()); i++)
    {
        ICrafting* icrafting = crafters[i];
        if (brewTime != tileBrewingStand->getBrewTime())
        {
            icrafting->updateCraftingInventoryInfo(this, 0, tileBrewingStand->getBrewTime());
        }
    }
    brewTime = tileBrewingStand->getBrewTime();
}

void ContainerBrewingStand::updateProgressBar(int i, int j)
{
    if (i == 0)
    {
        tileBrewingStand->setBrewTime(j);
    }
}

bool ContainerBrewingStand::canInteractWith(EntityPlayer* entityplayer)
{
    return tileBrewingStand->isUseableByPlayer(entityplayer);
}

ItemStack* ContainerBrewingStand::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];
    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();
        if ((i >= 0 && i <= 2) || i == 3)
        {
            if (!mergeItemStack(itemstack1, 4, 40, true)) return nullptr;
        }
        else if (i >= 4 && i < 31)
        {
            if (!mergeItemStack(itemstack1, 31, 40, false)) return nullptr;
        }
        else if (i >= 31 && i < 40)
        {
            if (!mergeItemStack(itemstack1, 4, 31, false)) return nullptr;
        }
        else if (!mergeItemStack(itemstack1, 4, 40, false))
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
