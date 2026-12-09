#include "world/entity/item/EntityItem.h"

#include "nbt/NBTTagCompound.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/level/block/Block.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <algorithm>
#include <cmath>

namespace RevisionEngine
{

EntityItem::EntityItem(World* world, double d, double d1, double d2, ItemStack* itemstack) : Entity(world)
{
    age = 0;
    health = 5;
    field_804_d = (float)(rand->nextDouble() * 3.1415926535897931 * 2.0);
    setSize(0.25f, 0.25f);
    yOffset = height / 2.0f;
    setPosition(d, d1, d2);
    item = itemstack;
    rotationYaw = (float)(rand->nextDouble() * 360.0);
    motionX = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612);
    motionY = 0.20000000298023224;
    motionZ = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612);
    delayBeforeCanPickup = 0;
}

EntityItem::EntityItem(World* world) : Entity(world)
{
    age = 0;
    health = 5;
    field_804_d = (float)(rand->nextDouble() * 3.1415926535897931 * 2.0);
    setSize(0.25f, 0.25f);
    yOffset = height / 2.0f;
    delayBeforeCanPickup = 0;
}

const std::string EntityItem::getEntityString()
{
    return "Item";
}

void EntityItem::setAgeToCreativeDespawnTime()
{
    age = 4800;
}

void EntityItem::onUpdate()
{
    Entity::onUpdate();
    if (delayBeforeCanPickup > 0)
    {
        delayBeforeCanPickup--;
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    motionY -= 0.039999999105930328;
    noClip = pushOutOfBlocks(posX, (boundingBox->minY + boundingBox->maxY) / 2.0, posZ);
    moveEntity(motionX, motionY, motionZ);
    bool flag = static_cast<int>(prevPosX) != static_cast<int>(posX) || static_cast<int>(prevPosY) != static_cast<int>(posY) || static_cast<int>(prevPosZ) != static_cast<int>(posZ);

    // Java 1.5.2: the lava bob and the nearby-stack merge both run when the
    // item crosses a block boundary (and every 25 ticks as a fallback).
    if (flag || ticksExisted % 25 == 0)
    {
        if (worldObj->getBlockMaterial(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ)) == Material::lava)
        {
            motionY = 0.20000000298023224;
            motionX = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
            motionZ = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
            worldObj->playSoundAtEntity(this, "random.fizz", 0.4f, 2.0f + rand->nextFloat() * 0.4f);
        }
        if (!worldObj->multiplayerWorld)
        {
            searchForOtherItemsNearby();
        }
    }
    float f = 0.98f;
    if (onGround)
    {
        f = 0.5880001f;
        int i = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(boundingBox->minY) - 1, RevisionEngine::util::MathHelper::floor_double(posZ));
        if (i > 0)
        {
            f = Block::blocksList[i]->slipperiness * 0.98f;
        }
    }
    motionX *= f;
    motionY *= 0.98000001907348633;
    motionZ *= f;
    if (onGround)
    {
        motionY *= -0.5;
    }
    age++;
    if (!worldObj->multiplayerWorld && age >= 6000)
    {
        setEntityDead();
    }
}

void EntityItem::searchForOtherItemsNearby()
{
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityItem>(boundingBox->expand(0.5, 0.0, 0.5));
    for (std::size_t i = 0; i < list.size(); i++)
    {
        combineItems(static_cast<EntityItem*>(list[i]));
    }
}

bool EntityItem::combineItems(EntityItem* other)
{
    if (other == this)
    {
        return false;
    }
    if (other->isEntityAlive() && isEntityAlive())
    {
        ItemStack* itemstack = item;
        ItemStack* itemstack1 = other->item;
        if (itemstack1->getItem() != itemstack->getItem())
        {
            return false;
        }
        if ((itemstack1->stackTagCompound == nullptr) ^ (itemstack->stackTagCompound == nullptr))
        {
            return false;
        }
        if (itemstack1->stackTagCompound != nullptr && (itemstack->stackTagCompound == nullptr || !itemstack1->stackTagCompound->equals(*itemstack->stackTagCompound)))
        {
            return false;
        }
        if (itemstack1->getHasSubtypes() && itemstack1->getItemDamage() != itemstack->getItemDamage())
        {
            return false;
        }
        if (itemstack1->stackSize < itemstack->stackSize)
        {
            return other->combineItems(this);
        }
        if (itemstack1->stackSize + itemstack->stackSize > itemstack1->getMaxStackSize())
        {
            return false;
        }
        itemstack1->stackSize += itemstack->stackSize;
        other->delayBeforeCanPickup = std::max(other->delayBeforeCanPickup, delayBeforeCanPickup);
        other->age = std::min(other->age, age);
        other->item = itemstack1;
        setEntityDead();
        return true;
    }
    return false;
}

bool EntityItem::handleWaterMovement()
{
    return worldObj->handleMaterialAcceleration(boundingBox, Material::water, this);
}

void EntityItem::dealFireDamage(int i)
{
    attackEntityFrom(DamageSource::inFire, i);
}

bool EntityItem::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)damagesource;
    setBeenAttacked();
    health -= i;
    if (health <= 0)
    {
        setEntityDead();
    }
    return false;
}

void EntityItem::writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("Health", static_cast<std::int16_t>(static_cast<std::int8_t>(health)));
    nbttagcompound->setShort("Age", static_cast<std::int16_t>(age));
    if (item != nullptr)
    {
        nbttagcompound->setCompoundTag("Item", item->writeToNBT(new RevisionEngine::nbt::NBTTagCompound()));
    }
}

void EntityItem::readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    health = nbttagcompound->getShort("Health") & 0xff;
    age = nbttagcompound->getShort("Age");
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = nbttagcompound->getCompoundTag("Item");
    item = ItemStack::loadItemStackFromNBT(nbttagcompound1);
    if (item == nullptr)
    {
        setEntityDead();
    }
}

bool EntityItem::canTriggerWalking()
{
    return false;
}

void EntityItem::entityInit()
{
}

void EntityItem::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    int i = item->stackSize;
    if (delayBeforeCanPickup == 0 && entityplayer->inventory->addItemStackToInventory(item))
    {
        if (item->itemID == Block::wood->blockID)
        {
            entityplayer->triggerAchievement(AchievementList::mineWood);
        }
        if (item->itemID == Item::leather->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::killCow);
        }
        if (item->itemID == Item::diamond->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::diamonds);
        }
        if (item->itemID == Item::blazeRod->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::blazeRod);
        }
        worldObj->playSoundAtEntity(this, "random.pop", 0.2f, ((rand->nextFloat() - rand->nextFloat()) * 0.7f + 1.0f) * 2.0f);
        entityplayer->onItemPickup(this, i);
        if (item->stackSize <= 0)
        {
            setEntityDead();
        }
    }
}

} // namespace RevisionEngine
