#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class ContainerEnchantment;

// Enchanting table slot for the item to enchant.
class SlotEnchantment : public Slot
{
public:
    SlotEnchantment(ContainerEnchantment* container, IInventory* inventory, int index, int x, int y);

    bool isItemValid(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
