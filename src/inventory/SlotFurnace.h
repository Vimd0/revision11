#pragma once

#include "inventory/Slot.h"

namespace RevisionEngine
{

class EntityPlayer;
class IInventory;
class ItemStack;

class SlotFurnace : public Slot
{
public:
    SlotFurnace(EntityPlayer* player, IInventory* inventory, int index, int x, int y);

    bool isItemValid(ItemStack* itemstack) override;
    void onPickupFromSlot(ItemStack* itemstack) override;

private:
    EntityPlayer* thePlayer;
};

} // namespace RevisionEngine

