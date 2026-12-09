#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class ContainerPlayer;
class InventoryPlayer;

class SlotArmor : public Slot
{
public:
    SlotArmor(ContainerPlayer* containerplayer, InventoryPlayer* inventoryplayer, int i, int j, int k, int l);

    bool isItemValid(ItemStack* itemstack) override;
    int getBackgroundIconIndex() override;

private:
    int armorType;
};

} // namespace RevisionEngine

