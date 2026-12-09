#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// Interface for a slot-backed item inventory.
class IInventory
{
public:
    virtual ~IInventory() = default;

    virtual int getSizeInventory() = 0;
    virtual ItemStack* getStackInSlot(int i) = 0;
    virtual ItemStack* decrStackSize(int i, int j) = 0;
    virtual void setInventorySlotContents(int i, ItemStack* itemstack) = 0;
    virtual std::string getInvName() = 0;
    virtual int getInventoryStackLimit() = 0;
    virtual void onInventoryChanged() = 0;
    virtual bool isUseableByPlayer(EntityPlayer* entityplayer) = 0;
    virtual void openChest() = 0;
    virtual void closeChest() = 0;
};

} // namespace RevisionEngine
