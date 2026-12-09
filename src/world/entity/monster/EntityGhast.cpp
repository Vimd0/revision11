#include "world/entity/monster/EntityGhast.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/projectile/EntityFireball.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;
using RevisionEngine::util::Vec3D;

EntityGhast::EntityGhast(World* world) : EntityFlying(world), courseChangeCooldown(0), waypointX(0.0), waypointY(0.0), waypointZ(0.0), prevAttackCounter(0), field_40117_b(0), targetedEntity(nullptr), aggroCooldown(0), affectionateScreamPlayed(false)
{
    entityInit();
    texture = "/mob/ghast.png";
    setSize(4.0f, 4.0f);
    immuneToFire = true;
    experienceValue = 5;
    setEntityHealth(getMaxHealth());
}

const std::string EntityGhast::getEntityString()
{
    return "Ghast";
}

bool EntityGhast::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (damagesource->getDamageType() == "fireball")
    {
        EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(damagesource->getEntity());
        if (entityplayer != nullptr)
        {
            EntityLiving::attackEntityFrom(damagesource, 1000);
            entityplayer->triggerAchievement(AchievementList::ghast);
            return true;
        }
    }
    return EntityLiving::attackEntityFrom(damagesource, i);
}

void EntityGhast::entityInit()
{
    EntityFlying::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
}

int EntityGhast::getMaxHealth()
{
    return 10;
}

void EntityGhast::onUpdate()
{
    EntityFlying::onUpdate();
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    texture = byte0 != 1 ? "/mob/ghast.png" : "/mob/ghast_fire.png";
}

void EntityGhast::updateEntityActionState()
{
    if (!worldObj->multiplayerWorld && worldObj->difficultySetting == 0)
    {
        setEntityDead();
    }
    despawnEntity();
    prevAttackCounter = field_40117_b;
    double d = waypointX - posX;
    double d1 = waypointY - posY;
    double d2 = waypointZ - posZ;
    double d3 = MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2);
    if (d3 < 1.0 || d3 > 60.0)
    {
        waypointX = posX + (double)((rand->nextFloat() * 2.0f - 1.0f) * 16.0f);
        waypointY = posY + (double)((rand->nextFloat() * 2.0f - 1.0f) * 16.0f);
        waypointZ = posZ + (double)((rand->nextFloat() * 2.0f - 1.0f) * 16.0f);
    }
    if (courseChangeCooldown-- <= 0)
    {
        courseChangeCooldown += rand->nextInt(5) + 2;
        if (isCourseTraversable(waypointX, waypointY, waypointZ, d3))
        {
            motionX += (d / d3) * 0.10000000000000001;
            motionY += (d1 / d3) * 0.10000000000000001;
            motionZ += (d2 / d3) * 0.10000000000000001;
        }
        else
        {
            waypointX = posX;
            waypointY = posY;
            waypointZ = posZ;
        }
    }
    if (targetedEntity != nullptr && targetedEntity->isDead)
    {
        targetedEntity = nullptr;
    }
    if (targetedEntity == nullptr)
    {
        affectionateScreamPlayed = false;
    }
    if (targetedEntity == nullptr || aggroCooldown-- <= 0)
    {
        targetedEntity = worldObj->getClosestVulnerablePlayerToEntity(this, 100.0);
        if (targetedEntity != nullptr)
        {
            aggroCooldown = 20;
        }
    }
    double d4 = 64.0;
    if (targetedEntity != nullptr && targetedEntity->getDistanceSqToEntity(this) < d4 * d4)
    {
        double d5 = targetedEntity->posX - posX;
        double d6 = (targetedEntity->boundingBox->minY + (double)(targetedEntity->height / 2.0f)) - (posY + (double)(height / 2.0f));
        double d7 = targetedEntity->posZ - posZ;
        renderYawOffset = rotationYaw = (-(float)MathHelper::atan2(d5, d7) * 180.0f) / 3.141593f;
        if (canEntityBeSeen(targetedEntity))
        {
            if (!affectionateScreamPlayed)
            {
                // Plays once when the Ghast first locks on;
                // losing sight of the player re-arms the cue.
                worldObj->playSoundAtEntity(this, "mob.ghast.affectionate scream", 1.0f, (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
                affectionateScreamPlayed = true;
            }
            if (field_40117_b == 10)
            {
                worldObj->playAuxSFXAtEntity(nullptr, 1007, (int)posX, (int)posY, (int)posZ, 0);
            }
            field_40117_b++;
            if (field_40117_b == 20)
            {
                worldObj->playAuxSFXAtEntity(nullptr, 1008, (int)posX, (int)posY, (int)posZ, 0);
                // EntityLiving constructor that normalizes the direction.
                EntityFireball* entityfireball = new EntityFireball(worldObj, this, d5, d6, d7);
                double d8 = 4.0;
                RevisionEngine::util::Vec3D* vec3d = getLook(1.0f);
                entityfireball->posX = posX + vec3d->xCoord * d8;
                entityfireball->posY = posY + (double)(height / 2.0f) + 0.5;
                entityfireball->posZ = posZ + vec3d->zCoord * d8;
                worldObj->spawnEntityInWorld(entityfireball);
                field_40117_b = -40;
            }
        }
        else
        {
            affectionateScreamPlayed = false;
            if (field_40117_b > 0)
            {
                field_40117_b--;
            }
        }
    }
    else
    {
        affectionateScreamPlayed = false;
        renderYawOffset = rotationYaw = (-(float)MathHelper::atan2(motionX, motionZ) * 180.0f) / 3.141593f;
        if (field_40117_b > 0)
        {
            field_40117_b--;
        }
    }
    if (!worldObj->multiplayerWorld)
    {
        std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
        std::int8_t byte1 = (std::int8_t)(field_40117_b <= 10 ? 0 : 1);
        if (byte0 != byte1)
        {
            dataWatcher->updateObject(16, byte1);
        }
    }
}

bool EntityGhast::isCourseTraversable(double, double, double, double d3)
{
    double d4 = (waypointX - posX) / d3;
    double d5 = (waypointY - posY) / d3;
    double d6 = (waypointZ - posZ) / d3;
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = boundingBox->copy();
    for (int i = 1; (double)i < d3; i++)
    {
        axisalignedbb->offset(d4, d5, d6);
        if (worldObj->getCollidingBoundingBoxes(this, axisalignedbb).size() > 0)
        {
            return false;
        }
    }
    return true;
}

std::string EntityGhast::getLivingSound()
{
    return "mob.ghast.moan";
}

std::string EntityGhast::getHurtSound()
{
    return "mob.ghast.scream";
}

std::string EntityGhast::getDeathSound()
{
    return "mob.ghast.death";
}

float EntityGhast::getSoundVolume()
{
    return 10.0f;
}

int EntityGhast::getDropItemId()
{
    return Item::gunpowder->shiftedIndex;
}

void EntityGhast::dropFewItems(bool flag, int i)
{
    (void)flag;
    if (BetaContent::isBetaWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::gunpowder->shiftedIndex, 1);
        }
        return;
    }
    int j = rand->nextInt(2) + rand->nextInt(1 + i);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::ghastTear->shiftedIndex, 1);
    }
    j = rand->nextInt(3) + rand->nextInt(1 + i);
    for (int l = 0; l < j; l++)
    {
        dropItem(Item::gunpowder->shiftedIndex, 1);
    }
}

bool EntityGhast::getCanSpawnHere()
{
    return rand->nextInt(20) == 0 && EntityLiving::getCanSpawnHere() && worldObj->difficultySetting > 0;
}

int EntityGhast::getMaxSpawnedInChunk()
{
    return 1;
}

} // namespace RevisionEngine

