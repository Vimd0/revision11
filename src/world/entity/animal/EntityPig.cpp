#include "world/entity/animal/EntityPig.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/level/levelgen/PocketContent.h"
#include "nbt/NBTTagCompound.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityPig::EntityPig(World* world) : EntityAnimal(world)
{
    entityInit();
    texture = "/mob/pig.png";
    setSize(0.9f, 0.9f);
    experienceValue = 3;
    setEntityHealth(getMaxHealth());
}

const std::string EntityPig::getEntityString()
{
    return "Pig";
}

void EntityPig::entityInit()
{
    EntityAnimal::entityInit();
    dataWatcher->addObject(saddleDataID, static_cast<std::int8_t>(0));
}

int EntityPig::getMaxHealth()
{
    return 10;
}

bool EntityPig::interact(EntityPlayer* entityplayer)
{
    if (!EntityAnimal::interact(entityplayer))
    {
        if (getSaddled() && !worldObj->multiplayerWorld && (riddenByEntity == nullptr || riddenByEntity == entityplayer))
        {
            entityplayer->mountEntity(this);
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return true;
    }
}

void EntityPig::onLivingUpdate()
{
    EntityAnimal::onLivingUpdate();
}

bool EntityPig::getSaddled()
{
    return (dataWatcher->getWatchableObjectByte(saddleDataID) & 1) != 0;
}

void EntityPig::setSaddled(bool flag)
{
    if (flag)
    {
        dataWatcher->updateObject(saddleDataID, static_cast<std::int8_t>(1));
    }
    else
    {
        dataWatcher->updateObject(saddleDataID, static_cast<std::int8_t>(0));
    }
}

std::string EntityPig::getLivingSound()
{
    return "mob.pig";
}

std::string EntityPig::getHurtSound()
{
    return "mob.pig";
}

std::string EntityPig::getDeathSound()
{
    return "mob.pigdeath";
}

int EntityPig::getDropItemId()
{
    if (isBurning() && !PocketContent::isPocketWorld(worldObj))
    {
        return Item::porkCooked->shiftedIndex;
    }
    else
    {
        return Item::porkRaw->shiftedIndex;
    }
}

int EntityPig::getExperiencePoints(EntityPlayer*)
{
    return 3;
}

void EntityPig::onStruckByLightning(EntityLightningBolt*)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    EntityPigZombie* entitypigzombie = new EntityPigZombie(worldObj);
    entitypigzombie->setLocationAndAngles(posX, posY, posZ, rotationYaw, rotationPitch);
    worldObj->spawnEntityInWorld(entitypigzombie);
    setEntityDead();
}

void EntityPig::fall(float f)
{
    EntityLiving::fall(f);
    if (f > 5.0f)
    {
        EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(riddenByEntity);
        if (entityplayer != nullptr)
        {
            entityplayer->triggerAchievement(AchievementList::flyPig);
        }
    }
}

EntityAnimal* EntityPig::spawnBabyAnimal(EntityAnimal* mate)
{
    (void)mate;
    return new EntityPig(worldObj);
}

void EntityPig::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setBoolean("Saddle", getSaddled());
}

void EntityPig::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::readEntityFromNBT(nbttagcompound);
    setSaddled(nbttagcompound->getBoolean("Saddle"));
}

} // namespace RevisionEngine
