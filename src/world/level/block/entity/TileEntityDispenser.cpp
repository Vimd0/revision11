#include "world/level/block/entity/TileEntityDispenser.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "util/Random.h"

namespace RevisionEngine
{

TileEntityDispenser::TileEntityDispenser() : dispenserContents{nullptr}, dispenserRandom(new util::Random())
{
}

int TileEntityDispenser::getSizeInventory()
{
    return 9;
}

ItemStack* TileEntityDispenser::getStackInSlot(int i)
{
    return dispenserContents[i];
}

ItemStack* TileEntityDispenser::decrStackSize(int i, int j)
{
    if (dispenserContents[i] != nullptr)
    {
        if (dispenserContents[i]->stackSize <= j)
        {
            ItemStack* itemstack = dispenserContents[i];
            dispenserContents[i] = nullptr;
            onInventoryChanged();
            return itemstack;
        }
        ItemStack* itemstack1 = dispenserContents[i]->splitStack(j);
        if (dispenserContents[i]->stackSize == 0)
        {
            dispenserContents[i] = nullptr;
        }
        onInventoryChanged();
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

ItemStack* TileEntityDispenser::getRandomStackFromInventory()
{
    int i = -1;
    int j = 1;
    for (int k = 0; k < 9; k++)
    {
        if (dispenserContents[k] != nullptr && dispenserRandom->nextInt(j++) == 0)
        {
            i = k;
        }
    }

    if (i >= 0)
    {
        return decrStackSize(i, 1);
    }
    else
    {
        return nullptr;
    }
}

void TileEntityDispenser::setInventorySlotContents(int i, ItemStack* itemstack)
{
    dispenserContents[i] = itemstack;
    if (itemstack != nullptr && itemstack->stackSize > getInventoryStackLimit())
    {
        itemstack->stackSize = getInventoryStackLimit();
    }
    onInventoryChanged();
}

std::string TileEntityDispenser::getInvName()
{
    return "Trap";
}

void TileEntityDispenser::onInventoryChanged()
{
    TileEntity::onInventoryChanged();
}

int TileEntityDispenser::getInventoryStackLimit()
{
    return 64;
}

void TileEntityDispenser::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Items");
    dispenserContents[0] = nullptr;
    dispenserContents[1] = nullptr;
    dispenserContents[2] = nullptr;
    dispenserContents[3] = nullptr;
    dispenserContents[4] = nullptr;
    dispenserContents[5] = nullptr;
    dispenserContents[6] = nullptr;
    dispenserContents[7] = nullptr;
    dispenserContents[8] = nullptr;

    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = static_cast<RevisionEngine::nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
        int j = nbttagcompound1->getByte("Slot") & 0xff;
        if (j >= 0 && j < 9)
        {
            dispenserContents[j] = ItemStack::loadItemStackFromNBT(nbttagcompound1);
        }
    }
}

void TileEntityDispenser::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "Trap");
    TileEntity::writeToNBT(nbttagcompound);
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();

    for (int i = 0; i < 9; i++)
    {
        if (dispenserContents[i] != nullptr)
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
            nbttagcompound1->setByte("Slot", static_cast<std::int8_t>(i));
            dispenserContents[i]->writeToNBT(nbttagcompound1);
            nbttaglist->setTag(nbttagcompound1);
        }
    }

    nbttagcompound->setTag("Items", nbttaglist);
}

bool TileEntityDispenser::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->getBlockTileEntity(xCoord, yCoord, zCoord) != this)
    {
        return false;
    }
    return entityplayer->getDistanceSq(static_cast<double>(xCoord) + 0.5, static_cast<double>(yCoord) + 0.5, static_cast<double>(zCoord) + 0.5) <= 64.0;
}

void TileEntityDispenser::openChest()
{
}

void TileEntityDispenser::closeChest()
{
}

} // namespace RevisionEngine
