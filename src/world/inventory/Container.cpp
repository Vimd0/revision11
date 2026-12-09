#include "world/inventory/Container.h"
#include "world/inventory/Slot.h"
#include "world/inventory/ICrafting.h"
#include "world/item/ItemStack.h"
#include "world/inventory/IInventory.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/entity/player/EntityPlayer.h"

namespace RevisionEngine
{

Container::Container() : windowId(0), field_20917_a(0)
{
}

Container::~Container()
{
    for (Slot* slot : inventorySlots)
    {
        delete slot;
    }
    inventorySlots.clear();
    for (ItemStack* stack : inventoryItemStacks)
    {
        delete stack;
    }
    inventoryItemStacks.clear();
}

void Container::addSlot(Slot* slot)
{
    slot->slotNumber = static_cast<int>(inventorySlots.size());
    inventorySlots.push_back(slot);
    inventoryItemStacks.push_back(nullptr);
}

void Container::updateCraftingResults()
{
    for (size_t i = 0; i < inventorySlots.size(); i++)
    {
        ItemStack* itemstack = inventorySlots[i]->getStack();
        ItemStack* itemstack1 = inventoryItemStacks[i];
        if (ItemStack::areItemStacksEqual(itemstack1, itemstack))
        {
            continue;
        }
        itemstack1 = itemstack != nullptr ? itemstack->copy() : nullptr;
        inventoryItemStacks[i] = itemstack1;
        for (size_t j = 0; j < crafters.size(); j++)
        {
            crafters[j]->updateCraftingInventorySlot(this, static_cast<int>(i), itemstack1);
        }
    }
}

bool Container::enchantItem(EntityPlayer* entityplayer, int i)
{
    (void)entityplayer;
    (void)i;
    return false;
}

Slot* Container::getSlot(int i)
{
    if (i < 0 || i >= static_cast<int>(inventorySlots.size()))
    {
        return nullptr;
    }
    return inventorySlots[static_cast<std::size_t>(i)];
}

ItemStack* Container::transferStackInSlot(int i)
{
    Slot* slot = inventorySlots[i];
    if (slot != nullptr)
    {
        return slot->getStack();
    }
    else
    {
        return nullptr;
    }
}

ItemStack* Container::slotClick(int i, int j, bool flag, EntityPlayer* entityplayer)
{
    ItemStack* itemstack = nullptr;
    if (j > 1)
    {
        return nullptr;
    }
    InventoryPlayer* inventoryplayer = entityplayer->inventory;

    if (j < -1)
    {
        if (flag || i < 0 || i >= static_cast<int>(inventorySlots.size()))
        {
            return nullptr;
        }
        Slot* slot = inventorySlots[i];
        if (slot == nullptr)
        {
            return nullptr;
        }
        slot->onSlotChanged();

        if (j == -2)
        {
            ItemStack* cursor = inventoryplayer->getItemStack();
            if (cursor == nullptr || !slot->isItemValid(cursor) ||
                cursor->stackSize > slot->getSlotStackLimit())
            {
                return nullptr;
            }
            ItemStack* existing = slot->getStack();
            if (existing != nullptr)
            {
                itemstack = existing->copy();
            }
            // Ownership moves with the pointers: the cursor stack becomes the
            // slot contents, and the old slot stack becomes the cursor.
            slot->putStack(cursor);
            inventoryplayer->setItemStack(existing);
            return itemstack;
        }

        if (inventoryplayer->getItemStack() != nullptr)
        {
            return nullptr;
        }
        ItemStack* stack = slot->getStack();
        if (stack == nullptr)
        {
            return nullptr;
        }
        const int amount = -j - 2;
        if (amount <= 0 || amount > stack->stackSize)
        {
            return nullptr;
        }
        ItemStack* picked = slot->decrStackSize(amount);
        if (picked == nullptr)
        {
            return nullptr;
        }
        if (slot->getStack() != nullptr && slot->getStack()->stackSize == 0)
        {
            slot->putStack(nullptr);
        }
        inventoryplayer->setItemStack(picked);
        slot->onPickupFromSlot(picked);
        return picked->copy();
    }

    if (flag)
    {
        // Shift-click: quick-move via transferStackInSlot
        if (i >= 0)
        {
            ItemStack* itemstack1 = transferStackInSlot(i);
            if (itemstack1 != nullptr)
            {
                int k = itemstack1->itemID;
                itemstack = itemstack1->copy();
                Slot* slot1 = inventorySlots[i];
                if (slot1 != nullptr && slot1->getStack() != nullptr && slot1->getStack()->itemID == k)
                {
                    retrySlotClick(i, j, flag, entityplayer);
                }
            }
        }
    }
    else if (j == 0 || j == 1)
    {
        if (i == -999)
        {
            if (inventoryplayer->getItemStack() != nullptr)
            {
                if (j == 0)
                {
                    entityplayer->dropPlayerItem(inventoryplayer->getItemStack());
                    inventoryplayer->setItemStack(nullptr);
                }
                if (j == 1)
                {
                    entityplayer->dropPlayerItem(inventoryplayer->getItemStack()->splitStack(1));
                    if (inventoryplayer->getItemStack()->stackSize == 0)
                    {
                        inventoryplayer->setItemStack(nullptr);
                    }
                }
            }
        }
        else
        {
            if (i < 0)
            {
                return nullptr;
            }
            Slot* slot = inventorySlots[i];
            if (slot != nullptr)
            {
                slot->onSlotChanged();
                ItemStack* itemstack2 = slot->getStack();
                ItemStack* itemstack3 = inventoryplayer->getItemStack();
                if (itemstack2 != nullptr)
                {
                    itemstack = itemstack2->copy();
                }
                if (itemstack2 == nullptr)
                {
                    if (itemstack3 != nullptr && slot->isItemValid(itemstack3))
                    {
                        int l = j != 0 ? 1 : itemstack3->stackSize;
                        if (l > slot->getSlotStackLimit())
                        {
                            l = slot->getSlotStackLimit();
                        }
                        slot->putStack(itemstack3->splitStack(l));
                        if (itemstack3->stackSize == 0)
                        {
                            inventoryplayer->setItemStack(nullptr);
                        }
                    }
                }
                else if (itemstack3 == nullptr)
                {
                    int i1 = j != 0 ? (itemstack2->stackSize + 1) / 2 : itemstack2->stackSize;
                    ItemStack* itemstack5 = slot->decrStackSize(i1);
                    inventoryplayer->setItemStack(itemstack5);
                    if (itemstack2->stackSize == 0)
                    {
                        slot->putStack(nullptr);
                    }
                    slot->onPickupFromSlot(inventoryplayer->getItemStack());
                }
                else if (slot->isItemValid(itemstack3))
                {
                    if (itemstack2->itemID != itemstack3->itemID || (itemstack2->getHasSubtypes() && itemstack2->getItemDamage() != itemstack3->getItemDamage()) || !ItemStack::func_46154_a(itemstack2, itemstack3))
                    {
                        if (itemstack3->stackSize <= slot->getSlotStackLimit())
                        {
                            ItemStack* itemstack4 = itemstack2;
                            slot->putStack(itemstack3);
                            inventoryplayer->setItemStack(itemstack4);
                        }
                    }
                    else
                    {
                        int j1 = j != 0 ? 1 : itemstack3->stackSize;
                        if (j1 > slot->getSlotStackLimit() - itemstack2->stackSize)
                        {
                            j1 = slot->getSlotStackLimit() - itemstack2->stackSize;
                        }
                        if (j1 > itemstack3->getMaxStackSize() - itemstack2->stackSize)
                        {
                            j1 = itemstack3->getMaxStackSize() - itemstack2->stackSize;
                        }
                        itemstack3->splitStack(j1);
                        if (itemstack3->stackSize == 0)
                        {
                            inventoryplayer->setItemStack(nullptr);
                        }
                        itemstack2->stackSize += j1;
                    }
                }
                else if (itemstack2->itemID == itemstack3->itemID && itemstack3->getMaxStackSize() > 1 && (!itemstack2->getHasSubtypes() || itemstack2->getItemDamage() == itemstack3->getItemDamage()) && ItemStack::func_46154_a(itemstack2, itemstack3))
                {
                    int k1 = itemstack2->stackSize;
                    if (k1 > 0 && k1 + itemstack3->stackSize <= itemstack3->getMaxStackSize())
                    {
                        itemstack3->stackSize += k1;
                        itemstack2->splitStack(k1);
                        if (itemstack2->stackSize == 0)
                        {
                            slot->putStack(nullptr);
                        }
                        slot->onPickupFromSlot(inventoryplayer->getItemStack());
                    }
                }
            }
        }
    }
    return itemstack;
}

void Container::retrySlotClick(int i, int j, bool flag, EntityPlayer* entityplayer)
{
    slotClick(i, j, flag, entityplayer);
}

void Container::onCraftGuiClosed(EntityPlayer* entityplayer)
{
    InventoryPlayer* inventoryplayer = entityplayer->inventory;
    if (inventoryplayer->getItemStack() != nullptr)
    {
        entityplayer->dropPlayerItem(inventoryplayer->getItemStack());
        inventoryplayer->setItemStack(nullptr);
    }
}

void Container::onCraftMatrixChanged(IInventory* iinventory)
{
    (void)iinventory;
    updateCraftingResults();
}

void Container::putStackInSlot(int i, ItemStack* itemstack)
{
    Slot* slot = getSlot(i);
    if (slot != nullptr)
    {
        slot->putStack(itemstack);
    }
}

void Container::putStacksInSlots(std::vector<ItemStack*>& aitemstack)
{
    // The count is a server-supplied short (Packet104WindowItems) and was never
    // capped to the container size, so a chest could be told to fill 32767 slots.
    const size_t count = aitemstack.size() < inventorySlots.size() ? aitemstack.size() : inventorySlots.size();
    for (size_t i = 0; i < count; i++)
    {
        getSlot(static_cast<int>(i))->putStack(aitemstack[i]);
    }
}

void Container::updateProgressBar(int i, int j)
{
    (void)i;
    (void)j;
}

short Container::func_20111_a(InventoryPlayer* inventoryplayer)
{
    (void)inventoryplayer;
    field_20917_a++;
    return field_20917_a;
}

void Container::func_20113_a(short word0)
{
    (void)word0;
}

void Container::func_20110_b(short word0)
{
    (void)word0;
}

bool Container::mergeItemStack(ItemStack* itemstack, int i, int j, bool flag)
{
    bool flag1 = false;
    int k = i;
    if (flag)
    {
        k = j - 1;
    }
    if (itemstack->isStackable())
    {
        while (itemstack->stackSize > 0 && ((!flag && k < j) || (flag && k >= i)))
        {
            Slot* slot = inventorySlots[k];
            ItemStack* itemstack1 = slot->getStack();
            if (itemstack1 != nullptr && itemstack1->itemID == itemstack->itemID && (!itemstack->getHasSubtypes() || itemstack->getItemDamage() == itemstack1->getItemDamage()) && ItemStack::func_46154_a(itemstack, itemstack1))
            {
                int i1 = itemstack1->stackSize + itemstack->stackSize;
                if (i1 <= itemstack->getMaxStackSize())
                {
                    itemstack->stackSize = 0;
                    itemstack1->stackSize = i1;
                    slot->onSlotChanged();
                    flag1 = true;
                }
                else if (itemstack1->stackSize < itemstack->getMaxStackSize())
                {
                    itemstack->stackSize -= itemstack->getMaxStackSize() - itemstack1->stackSize;
                    itemstack1->stackSize = itemstack->getMaxStackSize();
                    slot->onSlotChanged();
                    flag1 = true;
                }
            }
            if (flag)
            {
                k--;
            }
            else
            {
                k++;
            }
        }
    }
    if (itemstack->stackSize > 0)
    {
        int l;
        if (flag)
        {
            l = j - 1;
        }
        else
        {
            l = i;
        }
        do
        {
            if ((!flag && l >= j) || (flag && l < i))
            {
                break;
            }
            Slot* slot1 = inventorySlots[l];
            ItemStack* itemstack2 = slot1->getStack();
            if (itemstack2 == nullptr)
            {
                slot1->putStack(itemstack->copy());
                slot1->onSlotChanged();
                itemstack->stackSize = 0;
                flag1 = true;
                break;
            }
            if (flag)
            {
                l--;
            }
            else
            {
                l++;
            }
        }
        while (true);
    }
    return flag1;
}

} // namespace RevisionEngine

