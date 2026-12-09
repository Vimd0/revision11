#include "world/inventory/ContainerBrewingStand.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/ICrafting.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/inventory/SlotBrewingStandPotion.h"
#include "world/inventory/SlotBrewingStandIngredient.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"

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
        if ((i < 0 || i > 2) && i != 3)
        {
            // From the player inventory: route the ingredient into slot 3 and
            // potions/glass bottles into slots 0-2, otherwise shuffle stacks.
            Slot* ingredientSlot = inventorySlots[3];
            if (!ingredientSlot->getHasStack() && ingredientSlot->isItemValid(itemstack1))
            {
                if (!mergeItemStack(itemstack1, 3, 4, false)) return nullptr;
            }
            else if (SlotBrewingStandPotion::canHoldPotion(itemstack))
            {
                if (!mergeItemStack(itemstack1, 0, 3, false)) return nullptr;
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
        }
        else
        {
            // From a brewing slot (0-3) → player inventory (4-40)
            if (!mergeItemStack(itemstack1, 4, 40, true)) return nullptr;
            slot->onSlotChange(itemstack1, itemstack);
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
