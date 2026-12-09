#include "world/level/block/entity/TileEntityChest.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"

namespace RevisionEngine
{

TileEntityChest::TileEntityChest() : chestContents{nullptr}, adjacentChestChecked(false), adjacentChestZNeg(nullptr), adjacentChestXPos(nullptr), adjacentChestXNeg(nullptr), adjacentChestZPos(nullptr), lidAngle(0.0f), prevLidAngle(0.0f), numUsingPlayers(0), ticksSinceSync(0)
{
}

int TileEntityChest::getSizeInventory()
{
    return 27;
}

ItemStack* TileEntityChest::getStackInSlot(int i)
{
    return chestContents[i];
}

ItemStack* TileEntityChest::decrStackSize(int i, int j)
{
    if (chestContents[i] != nullptr)
    {
        if (chestContents[i]->stackSize <= j)
        {
            ItemStack* itemstack = chestContents[i];
            chestContents[i] = nullptr;
            onInventoryChanged();
            return itemstack;
        }
        ItemStack* itemstack1 = chestContents[i]->splitStack(j);
        if (chestContents[i]->stackSize == 0)
        {
            chestContents[i] = nullptr;
        }
        onInventoryChanged();
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

void TileEntityChest::setInventorySlotContents(int i, ItemStack* itemstack)
{
    chestContents[i] = itemstack;
    if (itemstack != nullptr && itemstack->stackSize > getInventoryStackLimit())
    {
        itemstack->stackSize = getInventoryStackLimit();
    }
    onInventoryChanged();
}

std::string TileEntityChest::getInvName()
{
    return "Chest";
}

void TileEntityChest::onInventoryChanged()
{
    TileEntity::onInventoryChanged();
}

void TileEntityChest::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Items");
    for (int i = 0; i < 36; i++)
    {
        chestContents[i] = nullptr;
    }
    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = static_cast<RevisionEngine::nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
        int j = nbttagcompound1->getByte("Slot") & 0xff;
        if (j >= 0 && j < getSizeInventory())
        {
            chestContents[j] = ItemStack::loadItemStackFromNBT(nbttagcompound1);
        }
    }
}

void TileEntityChest::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Chest");
    TileEntity::writeToNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();
    for (int i = 0; i < getSizeInventory(); i++)
    {
        if (chestContents[i] != nullptr)
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
            nbttagcompound1->setByte("Slot", static_cast<std::int8_t>(i));
            chestContents[i]->writeToNBT(nbttagcompound1);
            nbttaglist->setTag(nbttagcompound1);
        }
    }
    nbttagcompound->setTag("Items", nbttaglist);
}

int TileEntityChest::getInventoryStackLimit()
{
    return 64;
}

bool TileEntityChest::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->getBlockTileEntity(xCoord, yCoord, zCoord) != this)
    {
        return false;
    }
    return entityplayer->getDistanceSq(static_cast<double>(xCoord) + 0.5, static_cast<double>(yCoord) + 0.5, static_cast<double>(zCoord) + 0.5) <= 64.0;
}

void TileEntityChest::updateContainingBlockInfo()
{
    TileEntity::updateContainingBlockInfo();
    adjacentChestChecked = false;
}

void TileEntityChest::checkForAdjacentChests()
{
    if (adjacentChestChecked)
    {
        return;
    }
    adjacentChestChecked = true;
    adjacentChestZNeg = nullptr;
    adjacentChestXPos = nullptr;
    adjacentChestXNeg = nullptr;
    adjacentChestZPos = nullptr;
    if (worldObj->getBlockId(xCoord - 1, yCoord, zCoord) == Block::chest->blockID)
    {
        adjacentChestXNeg = static_cast<TileEntityChest*>(worldObj->getBlockTileEntity(xCoord - 1, yCoord, zCoord));
    }
    if (worldObj->getBlockId(xCoord + 1, yCoord, zCoord) == Block::chest->blockID)
    {
        adjacentChestXPos = static_cast<TileEntityChest*>(worldObj->getBlockTileEntity(xCoord + 1, yCoord, zCoord));
    }
    if (worldObj->getBlockId(xCoord, yCoord, zCoord - 1) == Block::chest->blockID)
    {
        adjacentChestZNeg = static_cast<TileEntityChest*>(worldObj->getBlockTileEntity(xCoord, yCoord, zCoord - 1));
    }
    if (worldObj->getBlockId(xCoord, yCoord, zCoord + 1) == Block::chest->blockID)
    {
        adjacentChestZPos = static_cast<TileEntityChest*>(worldObj->getBlockTileEntity(xCoord, yCoord, zCoord + 1));
    }
    if (adjacentChestZNeg != nullptr)
    {
        adjacentChestZNeg->updateContainingBlockInfo();
    }
    if (adjacentChestZPos != nullptr)
    {
        adjacentChestZPos->updateContainingBlockInfo();
    }
    if (adjacentChestXPos != nullptr)
    {
        adjacentChestXPos->updateContainingBlockInfo();
    }
    if (adjacentChestXNeg != nullptr)
    {
        adjacentChestXNeg->updateContainingBlockInfo();
    }
}

void TileEntityChest::updateEntity()
{
    TileEntity::updateEntity();
    checkForAdjacentChests();
    if ((++ticksSinceSync % 20) * 4 == 0)
    {
        worldObj->playNoteAt(xCoord, yCoord, zCoord, 1, numUsingPlayers);
    }
    prevLidAngle = lidAngle;
    float f = 0.1f;
    if (numUsingPlayers > 0 && lidAngle == 0.0f && adjacentChestZNeg == nullptr && adjacentChestXNeg == nullptr)
    {
        double d = static_cast<double>(xCoord) + 0.5;
        double d1 = static_cast<double>(zCoord) + 0.5;
        if (adjacentChestZPos != nullptr)
        {
            d1 += 0.5;
        }
        if (adjacentChestXPos != nullptr)
        {
            d += 0.5;
        }
        worldObj->playSoundEffect(d, static_cast<double>(yCoord) + 0.5, d1, util::EnvironmentMode::isBetaTerrain() ? "random.door_open" : "random.chestopen", 0.5f, worldObj->rand->nextFloat() * 0.1f + 0.9f);
    }
    if ((numUsingPlayers == 0 && lidAngle > 0.0f) || (numUsingPlayers > 0 && lidAngle < 1.0f))
    {
        float f1 = lidAngle;
        if (numUsingPlayers > 0)
        {
            lidAngle += f;
        }
        else
        {
            lidAngle -= f;
        }
        if (lidAngle > 1.0f)
        {
            lidAngle = 1.0f;
        }
        float f2 = 0.5f;
        if (lidAngle < f2 && f1 >= f2 && adjacentChestZNeg == nullptr && adjacentChestXNeg == nullptr)
        {
            double d2 = static_cast<double>(xCoord) + 0.5;
            double d3 = static_cast<double>(zCoord) + 0.5;
            if (adjacentChestZPos != nullptr)
            {
                d3 += 0.5;
            }
            if (adjacentChestXPos != nullptr)
            {
                d2 += 0.5;
            }
            worldObj->playSoundEffect(d2, static_cast<double>(yCoord) + 0.5, d3, util::EnvironmentMode::isBetaTerrain() ? "random.door_close" : "random.chestclosed", 0.5f, worldObj->rand->nextFloat() * 0.1f + 0.9f);
        }
        if (lidAngle < 0.0f)
        {
            lidAngle = 0.0f;
        }
    }
}

void TileEntityChest::onTileEntityPowered(int i, int j)
{
    if (i == 1)
    {
        numUsingPlayers = j;
    }
}

void TileEntityChest::openChest()
{
    numUsingPlayers++;
    worldObj->playNoteAt(xCoord, yCoord, zCoord, 1, numUsingPlayers);
}

void TileEntityChest::closeChest()
{
    numUsingPlayers--;
    worldObj->playNoteAt(xCoord, yCoord, zCoord, 1, numUsingPlayers);
}

void TileEntityChest::invalidate()
{
    updateContainingBlockInfo();
    checkForAdjacentChests();
    TileEntity::invalidate();
}

} // namespace RevisionEngine

