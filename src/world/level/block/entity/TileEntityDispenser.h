#pragma once

#include "world/inventory/IInventory.h"
#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// Dispenser inventory that stores and shoots items.
class TileEntityDispenser : public TileEntity, public IInventory
{
public:
    TileEntityDispenser();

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
    ItemStack* getRandomStackFromInventory();

private:
    ItemStack* dispenserContents[9];
    RevisionEngine::util::Random* dispenserRandom;
};

} // namespace RevisionEngine
