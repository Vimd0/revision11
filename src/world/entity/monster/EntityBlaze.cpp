#include "world/entity/monster/EntityBlaze.h"

#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntitySmallFireball.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityBlaze::EntityBlaze(World* world) : EntityMob(world), heightOffsetUpdateTime(0), field_40152_d(0)
{
    entityInit();
    heightOffset = 0.5f;
    texture = "/mob/fire.png";
    setSize(0.6f, 1.8f);
    immuneToFire = true;
    attackStrength = 6;
    experienceValue = 10;
    setEntityHealth(getMaxHealth());
}

const std::string EntityBlaze::getEntityString()
{
    return "Blaze";
}

int EntityBlaze::getMaxHealth()
{
    return 20;
}

void EntityBlaze::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
}

std::string EntityBlaze::getLivingSound()
{
    return "mob.blaze.breathe";
}

std::string EntityBlaze::getHurtSound()
{
    return "mob.blaze.hit";
}

std::string EntityBlaze::getDeathSound()
{
    return "mob.blaze.death";
}

bool EntityBlaze::attackEntityFrom(DamageSource* damagesource, int i)
{
    return EntityMob::attackEntityFrom(damagesource, i);
}

void EntityBlaze::onDeath(DamageSource* damagesource)
{
    EntityLiving::onDeath(damagesource);
}

int EntityBlaze::getEntityBrightnessForRender(float)
{
    return 0xf000f0;
}

float EntityBlaze::getEntityBrightness(float)
{
    return 1.0f;
}

void EntityBlaze::onLivingUpdate()
{
    if (!worldObj->multiplayerWorld)
    {
        if (isWet())
        {
            attackEntityFrom(DamageSource::drown, 1);
        }
        heightOffsetUpdateTime--;
        if (heightOffsetUpdateTime <= 0)
        {
            heightOffsetUpdateTime = 100;
            heightOffset = 0.5f + (float)rand->nextGaussian() * 3.0f;
        }
        if (getEntityToAttack() != nullptr && getEntityToAttack()->posY + (double)getEntityToAttack()->getEyeHeight() > posY + (double)getEyeHeight() + (double)heightOffset)
        {
            motionY = motionY + (0.30000001192092896 - motionY) * 0.30000001192092896;
        }
    }
    if (rand->nextInt(24) == 0)
    {
        worldObj->playSoundEffect(posX + 0.5, posY + 0.5, posZ + 0.5, "fire.fire", 1.0f + rand->nextFloat(), rand->nextFloat() * 0.7f + 0.3f);
    }
    if (!onGround && motionY < 0.0)
    {
        motionY *= 0.59999999999999998;
    }
    for (int i = 0; i < 2; i++)
    {
        worldObj->spawnParticle("largesmoke", posX + (rand->nextDouble() - 0.5) * (double)width, posY + rand->nextDouble() * (double)height, posZ + (rand->nextDouble() - 0.5) * (double)width, 0.0, 0.0, 0.0);
    }
    EntityMob::onLivingUpdate();
}

void EntityBlaze::attackEntity(Entity* entity, float f)
{
    if (attackTime <= 0 && f < 2.0f && entity->boundingBox->maxY > boundingBox->minY && entity->boundingBox->minY < boundingBox->maxY)
    {
        attackTime = 20;
        attackEntityAsMob(entity);
    }
    else if (f < 30.0f)
    {
        double d = entity->posX - posX;
        double d1 = (entity->boundingBox->minY + (double)(entity->height / 2.0f)) - (posY + (double)(height / 2.0f));
        double d2 = entity->posZ - posZ;
        if (attackTime == 0)
        {
            field_40152_d++;
            if (field_40152_d == 1)
            {
                attackTime = 60;
                func_40150_a(true);
            }
            else if (field_40152_d <= 4)
            {
                attackTime = 6;
            }
            else
            {
                attackTime = 100;
                field_40152_d = 0;
                func_40150_a(false);
            }
            if (field_40152_d > 1)
            {
                float f1 = MathHelper::sqrt_float(f) * 0.5f;
                worldObj->playAuxSFXAtEntity(nullptr, 1009, (int)posX, (int)posY, (int)posZ, 0);
                for (int i = 0; i < 1; i++)
                {
                    // the EntityLiving constructor that normalizes direction.
                    EntitySmallFireball* entitysmallfireball = new EntitySmallFireball(worldObj, this, d + rand->nextGaussian() * (double)f1, d1, d2 + rand->nextGaussian() * (double)f1);
                    entitysmallfireball->posY = posY + (double)(height / 2.0f) + 0.5;
                    worldObj->spawnEntityInWorld(entitysmallfireball);
                }
            }
        }
        rotationYaw = (float)((std::atan2(d2, d) * 180.0) / 3.1415927410125732) - 90.0f;
        hasAttacked = true;
    }
}

void EntityBlaze::fall(float)
{
}

void EntityBlaze::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::writeEntityToNBT(nbttagcompound);
}

void EntityBlaze::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::readEntityFromNBT(nbttagcompound);
}

int EntityBlaze::getDropItemId()
{
    return Item::blazeRod->shiftedIndex;
}

bool EntityBlaze::isBurning()
{
    return func_40151_ac();
}

void EntityBlaze::dropFewItems(bool flag, int i)
{
    if (flag)
    {
        int j = rand->nextInt(2 + i);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::blazeRod->shiftedIndex, 1);
        }
    }
}

bool EntityBlaze::func_40151_ac()
{
    return (dataWatcher->getWatchableObjectByte(16) & 1) != 0;
}

void EntityBlaze::func_40150_a(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    if (flag)
    {
        byte0 = static_cast<std::int8_t>(byte0 | 1);
    }
    else
    {
        byte0 = static_cast<std::int8_t>(byte0 & 0xfe);
    }
    dataWatcher->updateObject(16, byte0);
}

bool EntityBlaze::func_40147_Y()
{
    return true;
}

} // namespace RevisionEngine

