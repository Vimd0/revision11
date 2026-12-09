#pragma once

#include "world/inventory/IInventory.h"
#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// Brewing stand inventory that controls the brew timer.
class TileEntityBrewingStand : public TileEntity, public IInventory
{
public:
    TileEntityBrewingStand();

    int getSizeInventory() override;
    ItemStack* getStackInSlot(int i) override;
    ItemStack* decrStackSize(int i, int j) override;
    void setInventorySlotContents(int i, ItemStack* itemstack) override;
    void onInventoryChanged() override;
    std::string getInvName() override;
    int getInventoryStackLimit() override;
    bool isUseableByPlayer(EntityPlayer* entityplayer) override;
    void openChest() override;
    void closeChest() override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void updateEntity() override;
    int getBrewTime();
    void setBrewTime(int i);
    int getFilledSlots();

private:
    bool canBrew();
    void brewPotions();
    int getPotionResult(int i, ItemStack* itemstack);
    ItemStack* brewingItemStacks[4];
    int brewTime;
    int filledSlots;
    int ingredientID;
};

} // namespace RevisionEngine
