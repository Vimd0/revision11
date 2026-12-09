#include "world/inventory/ContainerWorkbench.h"

#include "world/item/crafting/CraftingManager.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/inventory/InventoryCrafting.h"
#include "world/inventory/InventoryCraftResult.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/inventory/SlotCrafting.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ContainerWorkbench::ContainerWorkbench(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k) : craftResult(new InventoryCraftResult()), entityPlayer(inventoryplayer->player), worldObj(world), xCraft(i), yCraft(j), zCraft(k), craftTick(0)
{
    craftMatrix = new InventoryCrafting(this, 3, 3);

    // Crafting output slot
    addSlot(new SlotCrafting(inventoryplayer->player, craftMatrix, craftResult, 0, 124, 35));

    // 3x3 crafting grid
    for (int l = 0; l < 3; l++)
    {
        for (int i1 = 0; i1 < 3; i1++)
        {
            addSlot(new Slot(craftMatrix, i1 + l * 3, 30 + i1 * 18, 17 + l * 18));
        }
    }

    // Player inventory main (27 slots)
    for (int j1 = 0; j1 < 3; j1++)
    {
        for (int k1 = 0; k1 < 9; k1++)
        {
            addSlot(new Slot(inventoryplayer, k1 + j1 * 9 + 9, 8 + k1 * 18, 84 + j1 * 18));
        }
    }

    // Hotbar (9 slots)
    for (int l1 = 0; l1 < 9; l1++)
    {
        addSlot(new Slot(inventoryplayer, l1, 8 + l1 * 18, 142));
    }

    onCraftMatrixChanged(craftMatrix);
}

ContainerWorkbench::~ContainerWorkbench()
{
    delete craftMatrix;
    delete craftResult;
}

bool ContainerWorkbench::canInteractWith(EntityPlayer* entityplayer)
{
    return entityplayer->getDistanceSq(xCraft + 0.5, yCraft + 0.5, zCraft + 0.5) <= 64.0;
}

void ContainerWorkbench::onCraftMatrixChanged(IInventory*)
{
    craftResult->setInventorySlotContents(0,
        CraftingManager::getInstance()->findMatchingRecipe(*craftMatrix));
}

void ContainerWorkbench::onCraftGuiClosed(EntityPlayer* entityplayer)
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

ItemStack* ContainerWorkbench::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];

    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();

        // From crafting output (slot 0) → merge into player inventory (10-45)
        if (i == 0)
        {
            if (!mergeItemStack(itemstack1, 10, 46, true))
            {
                return nullptr;
            }
            slot->onSlotChanged();
        }
        // From player inventory main (10-36) → hotbar (37-45)
        else if (i >= 10 && i < 37)
        {
            if (!mergeItemStack(itemstack1, 37, 46, false))
            {
                return nullptr;
            }
        }
        // From hotbar (37-45) → player inventory main (10-36)
        else if (i >= 37 && i < 46)
        {
            if (!mergeItemStack(itemstack1, 10, 37, false))
            {
                return nullptr;
            }
        }
        // From crafting grid (1-9) → player inventory (10-45)
        else if (!mergeItemStack(itemstack1, 10, 46, false))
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

