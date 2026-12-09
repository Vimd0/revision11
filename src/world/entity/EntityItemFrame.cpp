#include "world/entity/EntityItemFrame.h"

#include "world/entity/DataWatcher.h"
#include "world/entity/DamageSource.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "nbt/NBTTagCompound.h"
#include "world/level/World.h"

namespace RevisionEngine
{

EntityItemFrame::EntityItemFrame(World* world) : EntityHanging(world), itemDropChance(1.0f)
{
    entityInit();
}

EntityItemFrame::EntityItemFrame(World* world, int x, int y, int z, int dir) : EntityHanging(world, x, y, z, dir), itemDropChance(1.0f)
{
    entityInit();
    setDirection(dir);
}

const std::string EntityItemFrame::getEntityString()
{
    return "ItemFrame";
}

bool EntityItemFrame::isInRangeToRenderDist(double d)
{
    double d1 = 16.0;
    d1 *= 64.0 * renderDistanceWeight;
    return d < d1 * d1;
}

void EntityItemFrame::entityInit()
{
    getDataWatcher()->addObject(2, static_cast<ItemStack*>(nullptr));
    getDataWatcher()->addObject(3, static_cast<std::int8_t>(0));
}

int EntityItemFrame::getWidthPixels() const
{
    return 9;
}

int EntityItemFrame::getHeightPixels() const
{
    return 9;
}

int EntityItemFrame::placementDirection(int rawDirection) const
{
    if (rawDirection == 0)
    {
        return 2;
    }
    if (rawDirection == 2)
    {
        return 0;
    }
    return rawDirection;
}

void EntityItemFrame::dropItemStack()
{
    entityDropItem(new ItemStack(Item::itemFrame), 0.0f);
    ItemStack* itemstack = getDisplayedItem();
    if (itemstack != nullptr && rand->nextFloat() < itemDropChance)
    {
        ItemStack* copy = itemstack->copy();
        copy->setItemFrame(nullptr);
        entityDropItem(copy, 0.0f);
    }
}

ItemStack* EntityItemFrame::getDisplayedItem()
{
    return getDataWatcher()->getWatchableObjectItemStack(2);
}

void EntityItemFrame::setDisplayedItem(ItemStack* itemstack)
{
    ItemStack* copy = itemstack->copy();
    copy->stackSize = 1;
    copy->setItemFrame(this);
    getDataWatcher()->updateObject(2, copy);
    getDataWatcher()->setObjectWatched(2);
}

int EntityItemFrame::getRotation()
{
    return getDataWatcher()->getWatchableObjectByte(3);
}

void EntityItemFrame::setItemRotation(int i)
{
    getDataWatcher()->updateObject(3, static_cast<std::int8_t>(i % 4));
}

void EntityItemFrame::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    if (getDisplayedItem() != nullptr)
    {
        nbttagcompound->setCompoundTag("Item", getDisplayedItem()->writeToNBT(new nbt::NBTTagCompound()));
        nbttagcompound->setByte("ItemRotation", static_cast<std::int8_t>(getRotation()));
        nbttagcompound->setFloat("ItemDropChance", itemDropChance);
    }
    EntityHanging::writeEntityToNBT(nbttagcompound);
}

void EntityItemFrame::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbt::NBTTagCompound* itemTag = nbttagcompound->getCompoundTag("Item");
    if (itemTag != nullptr && itemTag->getTags().size() > 0)
    {
        setDisplayedItem(ItemStack::loadItemStackFromNBT(itemTag));
        setItemRotation(nbttagcompound->getByte("ItemRotation"));
        if (nbttagcompound->hasKey("ItemDropChance"))
        {
            itemDropChance = nbttagcompound->getFloat("ItemDropChance");
        }
    }
    EntityHanging::readEntityFromNBT(nbttagcompound);
}

bool EntityItemFrame::interact(EntityPlayer* entityplayer)
{
    if (getDisplayedItem() == nullptr)
    {
        ItemStack* itemstack = entityplayer->getCurrentEquippedItem();
        if (itemstack != nullptr && !worldObj->multiplayerWorld)
        {
            setDisplayedItem(itemstack);
            if (!entityplayer->capabilities->depleteBuckets)
            {
                itemstack->stackSize--;
                if (itemstack->stackSize <= 0)
                {
                    entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
                }
            }
        }
    }
    else if (!worldObj->multiplayerWorld)
    {
        setItemRotation(getRotation() + 1);
    }
    return true;
}

} // namespace RevisionEngine
