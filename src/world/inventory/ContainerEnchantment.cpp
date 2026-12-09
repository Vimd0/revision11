#include "world/inventory/ContainerEnchantment.h"
#include "world/level/block/Block.h"
#include "world/item/enchantment/EnchantmentData.h"
#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/inventory/ICrafting.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/inventory/SlotEnchantment.h"
#include "world/inventory/SlotEnchantmentTable.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ContainerEnchantment::ContainerEnchantment(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k)
{
    tableInventory = new SlotEnchantmentTable(this, "Enchant", 1);
    field_40237_l = new util::Random();
    enchantLevels[0] = 0;
    enchantLevels[1] = 0;
    enchantLevels[2] = 0;
    nameSeed = 0;
    worldPointer = world;
    field_40241_i = i;
    field_40238_j = j;
    field_40239_k = k;
    addSlot(new SlotEnchantment(this, tableInventory, 0, 25, 47));
    for (int l = 0; l < 3; l++)
    {
        for (int j1 = 0; j1 < 9; j1++)
        {
            addSlot(new Slot(inventoryplayer, j1 + l * 9 + 9, 8 + j1 * 18, 84 + l * 18));
        }
    }
    for (int i1 = 0; i1 < 9; i1++)
    {
        addSlot(new Slot(inventoryplayer, i1, 8 + i1 * 18, 142));
    }
}

ContainerEnchantment::~ContainerEnchantment()
{
    delete tableInventory;
    delete field_40237_l;
}

void ContainerEnchantment::updateCraftingResults()
{
    Container::updateCraftingResults();
    for (int i = 0; i < static_cast<int>(crafters.size()); i++)
    {
        ICrafting* icrafting = crafters[i];
        icrafting->updateCraftingInventoryInfo(this, 0, enchantLevels[0]);
        icrafting->updateCraftingInventoryInfo(this, 1, enchantLevels[1]);
        icrafting->updateCraftingInventoryInfo(this, 2, enchantLevels[2]);
    }
}

void ContainerEnchantment::updateProgressBar(int i, int j)
{
    if (i >= 0 && i <= 2)
    {
        enchantLevels[i] = j;
    }
    else
    {
        Container::updateProgressBar(i, j);
    }
}

void ContainerEnchantment::onCraftMatrixChanged(IInventory* iinventory)
{
    if (iinventory == tableInventory)
    {
        ItemStack* itemstack = iinventory->getStackInSlot(0);
        if (itemstack == nullptr || !itemstack->isItemEnchantable())
        {
            for (int i = 0; i < 3; i++)
            {
                enchantLevels[i] = 0;
            }
        }
        else
        {
            nameSeed = field_40237_l->nextLong();
            if (!worldPointer->multiplayerWorld)
            {
                int j = 0;
                for (int k = -1; k <= 1; k++)
                {
                    for (int i1 = -1; i1 <= 1; i1++)
                    {
                        if ((k == 0 && i1 == 0) ||
                            worldPointer->isAirBlock(field_40241_i + i1, field_40238_j, field_40239_k + k) == false || worldPointer->isAirBlock(field_40241_i + i1, field_40238_j + 1, field_40239_k + k) == false)
                        {
                            continue;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1 * 2, field_40238_j, field_40239_k + k * 2) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1 * 2, field_40238_j + 1, field_40239_k + k * 2) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                        if (i1 == 0 || k == 0)
                        {
                            continue;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1 * 2, field_40238_j, field_40239_k + k) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1 * 2, field_40238_j + 1, field_40239_k + k) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1, field_40238_j, field_40239_k + k * 2) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                        if (worldPointer->getBlockId(field_40241_i + i1, field_40238_j + 1, field_40239_k + k * 2) == Block::bookShelf->blockID)
                        {
                            j++;
                        }
                    }
                }
                for (int l = 0; l < 3; l++)
                {
                    enchantLevels[l] = EnchantmentHelper::calcItemStackEnchantability(
                        *field_40237_l, l, j, itemstack);
                }
                updateCraftingResults();
            }
        }
    }
}

bool ContainerEnchantment::enchantItem(EntityPlayer* entityplayer, int i)
{
    ItemStack* itemstack = tableInventory->getStackInSlot(0);
    if (enchantLevels[i] > 0 && itemstack != nullptr &&
        (entityplayer->playerLevel >= enchantLevels[i] || entityplayer->capabilities->depleteBuckets))
    {
        if (!worldPointer->multiplayerWorld)
        {
            std::vector<EnchantmentData*> list =
                EnchantmentHelper::buildEnchantmentList(*field_40237_l, itemstack, enchantLevels[i]);
            if (!list.empty())
            {
                if (!entityplayer->capabilities->depleteBuckets)
                {
                    entityplayer->decreaseLevel(enchantLevels[i]);
                }
                for (int j = 0; j < static_cast<int>(list.size()); j++)
                {
                    EnchantmentData* enchantmentdata = list[j];
                    itemstack->addEnchantment(enchantmentdata->enchantmentobj, enchantmentdata->enchantmentLevel);
                }
                onCraftMatrixChanged(tableInventory);
            }
        }
        return true;
    }
    return false;
}

void ContainerEnchantment::onCraftGuiClosed(EntityPlayer* entityplayer)
{
    Container::onCraftGuiClosed(entityplayer);
    if (worldPointer->multiplayerWorld)
    {
        return;
    }
    ItemStack* itemstack = tableInventory->getStackInSlot(0);
    if (itemstack != nullptr)
    {
        entityplayer->dropPlayerItem(itemstack);
    }
}

bool ContainerEnchantment::canInteractWith(EntityPlayer* entityplayer)
{
    if (worldPointer->getBlockId(field_40241_i, field_40238_j, field_40239_k) !=
        Block::enchantmentTable->blockID)
    {
        return false;
    }
    return entityplayer->getDistanceSq(
        static_cast<double>(field_40241_i) + 0.5,
        static_cast<double>(field_40238_j) + 0.5,
        static_cast<double>(field_40239_k) + 0.5) <= 64.0;
}

ItemStack* ContainerEnchantment::transferStackInSlot(int i)
{
    ItemStack* itemstack = nullptr;
    Slot* slot = inventorySlots[i];
    if (slot != nullptr && slot->getHasStack())
    {
        ItemStack* itemstack1 = slot->getStack();
        itemstack = itemstack1->copy();
        if (i == 0)
        {
            if (!mergeItemStack(itemstack1, 1, 37, true)) return nullptr;
        }
        else
        {
            // Shift-clicking from the inventory moves one valid item into the
            // enchantment input slot (slot 0), preserving its NBT compound.
            Slot* enchantSlot = inventorySlots[0];
            if (enchantSlot->getHasStack() || !enchantSlot->isItemValid(itemstack1))
            {
                return nullptr;
            }
            if (itemstack1->hasTagCompound() && itemstack1->stackSize == 1)
            {
                enchantSlot->putStack(itemstack1->copy());
                itemstack1->stackSize = 0;
            }
            else if (itemstack1->stackSize >= 1)
            {
                enchantSlot->putStack(new ItemStack(itemstack1->itemID, 1, itemstack1->getItemDamage()));
                --itemstack1->stackSize;
            }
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
