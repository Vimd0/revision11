#include "world/entity/monster/EntityCreeper.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/EntityMob.h"
#include "world/entity/monster/EntitySkeleton.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

EntityCreeper::EntityCreeper(World* world) : EntityMob(world), lastActiveTime(0), timeSinceIgnited(0)
{
    entityInit();
    texture = "/mob/creeper.png";
    setSize(0.6f, 1.8f);
    experienceValue = 5;
    setEntityHealth(getMaxHealth());
}

const std::string EntityCreeper::getEntityString()
{
    return "Creeper";
}

void EntityCreeper::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(-1));
    dataWatcher->addObject(17, static_cast<std::int8_t>(0));
}

int EntityCreeper::getMaxHealth()
{
    return 20;
}

void EntityCreeper::onUpdate()
{
    lastActiveTime = timeSinceIgnited;
    if (worldObj->multiplayerWorld)
    {
        int i = getCreeperState();
        if (i > 0 && timeSinceIgnited == 0)
        {
            worldObj->playSoundAtEntity(this, "random.fuse", 1.0f, 0.5f);
        }
        timeSinceIgnited += i;
        if (timeSinceIgnited < 0)
        {
            timeSinceIgnited = 0;
        }
        if (timeSinceIgnited >= 30)
        {
            timeSinceIgnited = 30;
        }
    }
    EntityMob::onUpdate();
    if (entityToAttack == nullptr && timeSinceIgnited > 0)
    {
        setCreeperState(-1);
        timeSinceIgnited--;
        if (timeSinceIgnited < 0)
        {
            timeSinceIgnited = 0;
        }
    }
}

std::string EntityCreeper::getHurtSound()
{
    return "mob.creeper";
}

std::string EntityCreeper::getDeathSound()
{
    return "mob.creeperdeath";
}

void EntityCreeper::onDeath(DamageSource* damagesource)
{
    EntityLiving::onDeath(damagesource);
    if (!PocketContent::isPocketWorld(worldObj) && dynamic_cast<EntitySkeleton*>(damagesource->getEntity()) != nullptr)
    {
        dropItem(Item::record13->shiftedIndex + rand->nextInt(BetaContent::isBetaWorld(worldObj) ? 2 : 10), 1);
    }
}

void EntityCreeper::attackEntity(Entity*, float f)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    int i = getCreeperState();
    if ((i <= 0 && f < 3.0f) || (i > 0 && f < 7.0f))
    {
        if (timeSinceIgnited == 0)
        {
            worldObj->playSoundAtEntity(this, "random.fuse", 1.0f, 0.5f);
        }
        setCreeperState(1);
        timeSinceIgnited++;
        if (timeSinceIgnited >= 30)
        {
            if (getPowered())
            {
                worldObj->createExplosion(this, posX, posY, posZ, 6.0f);
            }
            else
            {
                worldObj->createExplosion(this, posX, posY, posZ, 3.0f);
            }
            setEntityDead();
        }
        hasAttacked = true;
    }
    else
    {
        setCreeperState(-1);
        timeSinceIgnited--;
        if (timeSinceIgnited < 0)
        {
            timeSinceIgnited = 0;
        }
    }
}

void EntityCreeper::attackBlockedEntity(Entity*, float)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    if (timeSinceIgnited > 0)
    {
        setCreeperState(-1);
        timeSinceIgnited--;
        if (timeSinceIgnited < 0)
        {
            timeSinceIgnited = 0;
        }
    }
}

bool EntityCreeper::getPowered()
{
    return dataWatcher->getWatchableObjectByte(17) == 1;
}

float EntityCreeper::getFlashTime(float f)
{
    return ((float)lastActiveTime + (float)(timeSinceIgnited - lastActiveTime) * f) / 28.0f;
}

int EntityCreeper::getDropItemId()
{
    return Item::gunpowder->shiftedIndex;
}

int EntityCreeper::getCreeperState()
{
    return dataWatcher->getWatchableObjectByte(16);
}

void EntityCreeper::setCreeperState(int i)
{
    dataWatcher->updateObject(16, static_cast<std::int8_t>(i));
}

void EntityCreeper::onStruckByLightning(EntityLightningBolt* entitylightningbolt)
{
    Entity::onStruckByLightning(entitylightningbolt);
    dataWatcher->updateObject(17, static_cast<std::int8_t>(1));
}

void EntityCreeper::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::writeEntityToNBT(nbttagcompound);
    if (dataWatcher->getWatchableObjectByte(17) == 1)
    {
        nbttagcompound->setBoolean("powered", true);
    }
}

void EntityCreeper::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::readEntityFromNBT(nbttagcompound);
    dataWatcher->updateObject(17, static_cast<std::int8_t>(nbttagcompound->getBoolean("powered") ? 1 : 0));
}

} // namespace RevisionEngine

