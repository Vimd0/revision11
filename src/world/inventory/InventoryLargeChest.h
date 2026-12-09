#pragma once

#include "world/inventory/IInventory.h"

#include <string>

namespace RevisionEngine
{

class ItemStack;

// Combined inventory for a double chest.
class InventoryLargeChest : public IInventory
{
public:
    InventoryLargeChest(const std::string& name, IInventory* upper, IInventory* lower);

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
    std::string name;
    IInventory* upperChest;
    IInventory* lowerChest;
};

} // namespace RevisionEngine
