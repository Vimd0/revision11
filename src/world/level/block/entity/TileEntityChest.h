#pragma once

#include "world/inventory/IInventory.h"
#include "world/level/block/entity/TileEntity.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// Chest inventory that pairs with a neighboring chest.
class TileEntityChest : public TileEntity, public IInventory
{
public:
    ItemStack* chestContents[36];
    bool adjacentChestChecked;
    TileEntityChest* adjacentChestZNeg;
    TileEntityChest* adjacentChestXPos;
    TileEntityChest* adjacentChestXNeg;
    TileEntityChest* adjacentChestZPos;
    float lidAngle;
    float prevLidAngle;
    int numUsingPlayers;

    TileEntityChest();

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
    void updateContainingBlockInfo() override;
    void checkForAdjacentChests();
    void updateEntity() override;
    void onTileEntityPowered(int i, int j) override;
    void invalidate() override;

private:
    int ticksSinceSync;
};

} // namespace RevisionEngine

