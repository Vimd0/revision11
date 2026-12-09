#pragma once

#include "world/inventory/IInventory.h"

namespace RevisionEngine
{

// Single-slot inventory that holds a crafting result.
class InventoryCraftResult : public IInventory
{
public:
    InventoryCraftResult();

    int getSizeInventory() override;
    ItemStack* getStackInSlot(int i) override;
    ItemStack* decrStackSize(int i, int j) override;
    void setInventorySlotContents(int i, ItemStack* itemstack) override;
    std::string getInvName() override;
    int getInventoryStackLimit() override;
    void onInventoryChanged() override;
    bool isUseableByPlayer(EntityPlayer* entityplayer) override;
    void openChest() override;
    void closeChest() override;

private:
    ItemStack* stackResult[1];
};

} // namespace RevisionEngine
