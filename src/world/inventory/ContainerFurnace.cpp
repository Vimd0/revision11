#include "world/inventory/ContainerFurnace.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/crafting/FurnaceRecipes.h"
#include "world/inventory/ICrafting.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/inventory/SlotFurnace.h"
#include "world/level/block/entity/TileEntityFurnace.h"

namespace RevisionEngine
{

ContainerFurnace::ContainerFurnace(InventoryPlayer* inventoryplayer, TileEntityFurnace* tileentityfurnace) : furnace(tileentityfurnace), lastCookTime(0), lastBurnTime(0), lastItemBurnTime(0)
{
    addSlot(new Slot(tileentityfurnace, 0, 56, 17));
    addSlot(new Slot(tileentityfurnace, 1, 56, 53));
    addSlot(new SlotFurnace(inventoryplayer->player, tileentityfurnace, 2, 116, 35));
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

void ContainerFurnace::updateCraftingResults()
{
    Container::updateCraftingResults();
    for (int i = 0; i < static_cast<int>(crafters.size()); i++)
    {
        ICrafting* icrafting = crafters[i];
        if (lastCookTime != furnace->furnaceCookTime)
        {
            icrafting->updateCraftingInventoryInfo(this, 0, furnace->furnaceCookTime);
        }
        if (lastBurnTime != furnace->furnaceBurnTime)
        {
            icrafting->updateCraftingInventoryInfo(this, 1, furnace->furnaceBurnTime);
        }
        if (lastItemBurnTime != furnace->currentItemBurnTime)
        {
            icrafting->updateCraftingInventoryInfo(this, 2, furnace->currentItemBurnTime);
        }
    }
    lastCookTime = furnace->furnaceCookTime;
    lastBurnTime = furnace->furnaceBurnTime;
    lastItemBurnTime = furnace->currentItemBurnTime;
}

void ContainerFurnace::updateProgressBar(int i, int j)
{
    if (i == 0) furnace->furnaceCookTime = j;
    if (i == 1) furnace->furnaceBurnTime = j;
    if (i == 2) furnace->currentItemBurnTime = j;
}

bool ContainerFurnace::canInteractWith(EntityPlayer* entityplayer)
{
    return furnace->isUseableByPlayer(entityplayer);
}

ItemStack* ContainerFurnace::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];
    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();
        if (i == 2)
        {
            if (!mergeItemStack(itemstack1, 3, 39, true)) return nullptr;
            slot->onSlotChange(itemstack1, itemstack);
        }
        else if (i != 1 && i != 0)
        {
            // From the player inventory: route smeltables into the ingredient
            // slot and fuels into the fuel slot, otherwise shuffle stacks.
            if (FurnaceRecipes::smelting()->getSmeltingResult(itemstack1->getItem()->shiftedIndex) != nullptr)
            {
                if (!mergeItemStack(itemstack1, 0, 1, false)) return nullptr;
            }
            else if (TileEntityFurnace::isItemFuel(itemstack1))
            {
                if (!mergeItemStack(itemstack1, 1, 2, false)) return nullptr;
            }
            else if (i >= 3 && i < 30)
            {
                if (!mergeItemStack(itemstack1, 30, 39, false)) return nullptr;
            }
            else if (i >= 30 && i < 39 && !mergeItemStack(itemstack1, 3, 30, false))
            {
                return nullptr;
            }
        }
        else if (!mergeItemStack(itemstack1, 3, 39, false))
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
