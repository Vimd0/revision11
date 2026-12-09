#include "world/inventory/ContainerPlayer.h"

#include "world/item/crafting/CraftingManager.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/InventoryCrafting.h"
#include "world/inventory/InventoryCraftResult.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/inventory/SlotArmor.h"
#include "world/inventory/SlotCrafting.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ContainerPlayer::ContainerPlayer(InventoryPlayer* inventoryplayer, bool) : craftResult(new InventoryCraftResult()), entityPlayer(inventoryplayer->player), craftTick(0)
{
    craftMatrix = new InventoryCrafting(this, 2, 2);

    addSlot(new SlotCrafting(inventoryplayer->player, craftMatrix, craftResult, 0, 144, 36));

    // 2x2 crafting grid — Java: (88 + i1*18, 26 + i*18)
    for (int i = 0; i < 2; i++)
    {
        for (int i1 = 0; i1 < 2; i1++)
        {
            addSlot(new Slot(craftMatrix, i1 + i * 2, 88 + i1 * 18, 26 + i * 18));
        }
    }

    // 4 armour slots
    for (int j = 0; j < 4; j++)
    {
        int j1 = j;
        addSlot(new SlotArmor(this, inventoryplayer, inventoryplayer->getSizeInventory() - 1 - j, 8, 8 + j * 18, j1));
    }

    // Player inventory main (27 slots) — Java: k1 + (k+1)*9 = 9..35
    for (int k = 0; k < 3; k++)
    {
        for (int k1 = 0; k1 < 9; k1++)
        {
            addSlot(new Slot(inventoryplayer, k1 + (k + 1) * 9, 8 + k1 * 18, 84 + k * 18));
        }
    }

    // Hotbar (9 slots)
    for (int l = 0; l < 9; l++)
    {
        addSlot(new Slot(inventoryplayer, l, 8 + l * 18, 142));
    }

    onCraftMatrixChanged(craftMatrix);
}

ContainerPlayer::~ContainerPlayer()
{
    delete craftMatrix;
    delete craftResult;
}

bool ContainerPlayer::canInteractWith(EntityPlayer* /*entityplayer*/)
{
    return true;
}

void ContainerPlayer::onCraftMatrixChanged(IInventory* /*iinventory*/)
{
    craftResult->setInventorySlotContents(0,
        CraftingManager::getInstance()->findMatchingRecipe(*craftMatrix));
}

void ContainerPlayer::onCraftGuiClosed(EntityPlayer* entityplayer)
{
    Container::onCraftGuiClosed(entityplayer);
    if (!entityplayer->worldObj->multiplayerWorld)
    {
        for (int i = 0; i < craftMatrix->getSizeInventory(); i++)
        {
            ItemStack* itemstack = craftMatrix->getStackInSlot(i);
            if (itemstack != nullptr)
            {
                entityplayer->dropPlayerItemWithRandomChoice(itemstack, false);
                craftMatrix->setInventorySlotContents(i, nullptr);
            }
        }
    }
}

ItemStack* ContainerPlayer::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];

    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();

        // From crafting output (slot 0) → merge into player inventory (9-44)
        if (i == 0)
        {
            if (!mergeItemStack(itemstack1, 9, 45, true))
            {
                return nullptr;
            }
            slot->onSlotChange(itemstack1, itemstack);
        }
        // From crafting grid (1-4) → player inventory (9-44)
        else if (i >= 1 && i < 5)
        {
            if (!mergeItemStack(itemstack1, 9, 45, false))
            {
                return nullptr;
            }
        }
        // From armour slots (5-8) → player inventory (9-44)
        else if (i >= 5 && i < 9)
        {
            if (!mergeItemStack(itemstack1, 9, 45, false))
            {
                return nullptr;
            }
        }
        // From anywhere → matching empty armour slot (5-8) if it is armour
        else if (dynamic_cast<ItemArmor*>(itemstack->getItem()) != nullptr && !inventorySlots[5 + static_cast<ItemArmor*>(itemstack->getItem())->armorType]->getHasStack())
        {
            int k = 5 + static_cast<ItemArmor*>(itemstack->getItem())->armorType;
            if (!mergeItemStack(itemstack1, k, k + 1, false))
            {
                return nullptr;
            }
        }
        // From player inventory main (9-35) → hotbar (36-44)
        else if (i >= 9 && i < 36)
        {
            if (!mergeItemStack(itemstack1, 36, 45, false))
            {
                return nullptr;
            }
        }
        // From hotbar (36-44) → player inventory main (9-35)
        else if (i >= 36 && i < 45)
        {
            if (!mergeItemStack(itemstack1, 9, 36, false))
            {
                return nullptr;
            }
        }
        else if (!mergeItemStack(itemstack1, 9, 45, false))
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
            slot->onPickupFromSlot(itemstack);
        }
        else
        {
            return nullptr;
        }
    }

    return itemstack;
}

} // namespace RevisionEngine

