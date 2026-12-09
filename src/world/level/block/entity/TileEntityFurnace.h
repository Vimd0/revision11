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

// Furnace inventory that tracks fuel and smelting progress.
class TileEntityFurnace : public TileEntity, public IInventory
{
public:
    ItemStack* furnaceItemStacks[3];
    int furnaceBurnTime;
    int currentItemBurnTime;
    int furnaceCookTime;

    TileEntityFurnace();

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

    int getCookProgressScaled(int i);
    int getBurnTimeRemainingScaled(int i);
    bool isBurning();

    // Java 1.5.2 TileEntityFurnace.isItemFuel: an item is fuel when it has a non-zero burn time.
    static bool isItemFuel(ItemStack* itemstack);

private:
    bool canSmelt();
    void smeltItem();
    static int getItemBurnTime(ItemStack* itemstack);
};

} // namespace RevisionEngine
