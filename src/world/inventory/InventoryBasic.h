#pragma once

#include <string>
#include <vector>
#include "world/inventory/IInventory.h"

namespace RevisionEngine
{

class IInvBasic;

class InventoryBasic : public IInventory
{
public:
    InventoryBasic(const std::string& s, int i);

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

    void addListener(IInvBasic* listener);
    void removeListener(IInvBasic* listener);

private:
    std::string inventoryTitle;
    int slotsCount;
    ItemStack** inventoryContents;
    std::vector<IInvBasic*> field_20073_d;
};

} // namespace RevisionEngine
