#include "world/item/ItemQuiver.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

#include <algorithm>
#include <cmath>

namespace RevisionEngine
{

ItemQuiver::ItemQuiver(int i) : Item(i)
{
    maxStackSize = 1;
    setMaxDamage(MaxArrows);
}

int ItemQuiver::getMaxDamage()
{
    return MaxArrows;
}

int ItemQuiver::getArrowCount(const ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return 0;
    }
    const int arrows = itemstack->getItemDamage();
    if (arrows < 0)
    {
        return 0;
    }
    return arrows > MaxArrows ? MaxArrows : arrows;
}

int ItemQuiver::storeArrows(ItemStack* stack, InventoryPlayer* inventory)
{
    if (stack == nullptr || inventory == nullptr)
    {
        return 0;
    }
    int arrows = getArrowCount(stack);
    int stored = 0;
    for (int i = 0; i < inventory->getSizeInventory() && arrows < MaxArrows; i++)
    {
        ItemStack* slot = inventory->getStackInSlot(i);
        if (slot == nullptr || slot == stack || slot->itemID != Item::arrow->shiftedIndex)
        {
            continue;
        }
        const int take = std::min(slot->stackSize, MaxArrows - arrows);
        if (take <= 0)
        {
            continue;
        }
        slot->stackSize -= take;
        arrows += take;
        stored += take;
        if (slot->stackSize <= 0)
        {
            // setInventorySlotContents only stores the pointer, so the emptied
            // stack has to be released here.
            delete slot;
            inventory->setInventorySlotContents(i, nullptr);
        }
    }
    if (stored > 0)
    {
        stack->setItemDamage(arrows);
    }
    return stored;
}

ItemStack* ItemQuiver::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (itemstack == nullptr || world == nullptr || entityplayer == nullptr)
    {
        return itemstack;
    }
    if (storeArrows(itemstack, entityplayer->inventory) > 0)
    {
        world->playSoundAtEntity(entityplayer, "random.pop", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
    }
    return itemstack;
}

bool ItemQuiver::hasArrow(InventoryPlayer* inventory)
{
    if (inventory == nullptr)
    {
        return false;
    }
    for (int i = 0; i < inventory->getSizeInventory(); i++)
    {
        ItemStack* slot = inventory->getStackInSlot(i);
        if (slot != nullptr && slot->itemID == Item::quiver->shiftedIndex && getArrowCount(slot) > 0)
        {
            return true;
        }
    }
    return inventory->hasItem(Item::arrow->shiftedIndex);
}

bool ItemQuiver::consumeArrow(InventoryPlayer* inventory)
{
    if (inventory == nullptr)
    {
        return false;
    }
    // The first quiver that still holds an arrow pays for the shot.
    for (int i = 0; i < inventory->getSizeInventory(); i++)
    {
        ItemStack* slot = inventory->getStackInSlot(i);
        if (slot == nullptr || slot->itemID != Item::quiver->shiftedIndex)
        {
            continue;
        }
        const int arrows = getArrowCount(slot);
        if (arrows > 0)
        {
            slot->setItemDamage(arrows - 1);
            return true;
        }
    }
    // No quiver arrows left: fall back to the loose arrows in the inventory.
    return inventory->consumeInventoryItem(Item::arrow->shiftedIndex);
}

bool ItemQuiver::getCustomDamageBar(ItemStack* itemstack, int& width, int& colour)
{
    const int arrows = getArrowCount(itemstack);
    if (arrows <= 0)
    {
        // An empty quiver shows no bar at all.
        width = 0;
        colour = 0;
        return true;
    }
    const int full = (arrows * 255) / MaxArrows;
    width = std::max(1, static_cast<int>(std::round(13.0 * static_cast<double>(arrows) / static_cast<double>(MaxArrows))));
    colour = ((255 - full) << 16) | (full << 8);
    return true;
}

} // namespace RevisionEngine
