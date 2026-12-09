#include "world/entity/item/EntityCamera.h"

#include <cstdint>

#include "nbt/NBTTagCompound.h"
#include "world/entity/DamageSource.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/level/World.h"

namespace RevisionEngine
{

EntityCamera::EntityCamera(World* world) : EntityLiving(world), countdown(Countdown), owner(nullptr), activated(false)
{
    preventEntitySpawning = true;
    setSize(1.0f, 1.5f);
    yOffset = height * 0.5f - 0.25f;
    entityInit();
}

EntityCamera::EntityCamera(World* world, Entity* owner) : EntityCamera(world)
{
    this->owner = owner;
    if (owner != nullptr)
    {
        setPosition(owner->posX, owner->posY, owner->posZ);
        prevPosX = posX;
        prevPosY = posY;
        prevPosZ = posZ;
        rotationYaw = owner->rotationYaw;
        rotationPitch = owner->rotationPitch;
        prevRotationYaw = rotationYaw;
        prevRotationPitch = rotationPitch;
    }
}

const std::string EntityCamera::getEntityString()
{
    return "Camera";
}

int EntityCamera::getMaxHealth()
{
    return 1;
}

void EntityCamera::entityInit()
{
    EntityLiving::entityInit();
}

bool EntityCamera::canTriggerWalking()
{
    return false;
}

bool EntityCamera::canBeCollidedWith()
{
    return !isDead;
}

bool EntityCamera::canBePushed()
{
    return false;
}

float EntityCamera::getShadowSize()
{
    return 0.5f;
}

bool EntityCamera::interact(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    activated = true;
    return true;
}

bool EntityCamera::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (damagesource == nullptr || worldObj == nullptr || worldObj->multiplayerWorld)
    {
        return false;
    }
    (void)i;
    performHurtAnimation();
    setBeenAttacked();
    worldObj->setEntityState(this, static_cast<std::int8_t>(2));
    worldObj->playSoundAtEntity(this, getHurtSound(), getSoundVolume(), (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
    Entity* attacker = damagesource->getEntity();
    if (attacker != nullptr)
    {
        double d = attacker->posX - posX;
        double d1;
        for (d1 = attacker->posZ - posZ; d * d + d1 * d1 < 0.0001; d1 = (rand->nextDouble() - rand->nextDouble()) * 0.01)
        {
            d = (rand->nextDouble() - rand->nextDouble()) * 0.01;
        }
        attackedAtYaw = static_cast<float>((util::MathHelper::atan2(d1, d) * 180.0) / 3.1415926535897931) - rotationYaw;
        knockBack(attacker, 0, d, d1);
    }
    else
    {
        attackedAtYaw = static_cast<float>(static_cast<int>(rand->nextDouble() * 2.0) * 180);
    }
    return true;
}

void EntityCamera::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    Entity::onEntityUpdate();
    motionY -= 0.04;
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.98;
    motionY *= 0.98;
    motionZ *= 0.98;
    if (onGround)
    {
        motionX *= 0.7;
        motionZ *= 0.7;
        motionY *= -0.5;
    }
    if (hurtTime > 0)
    {
        hurtTime--;
    }
    if (!activated)
    {
        return;
    }
    countdown--;
    if (countdown <= 0)
    {
        setEntityDead();
    }
    else if (countdown == 8)
    {
        worldObj->takePicture(this);
        worldObj->spawnParticle("explode", posX, posY + 0.6, posZ, 0.0, 0.0, 0.0);
        worldObj->spawnParticle("explode", posX, posY + 0.8, posZ, 0.0, 0.0, 0.0);
        worldObj->spawnParticle("explode", posX, posY + 1.0, posZ, 0.0, 0.0, 0.0);
    }
    else if (countdown > 8)
    {
        worldObj->spawnParticle("smoke", posX, posY + 1.0, posZ, 0.0, 0.0, 0.0);
    }
}

bool EntityCamera::addEntityID(nbt::NBTTagCompound* nbttagcompound)
{
    // Cameras are never saved into the world.
    (void)nbttagcompound;
    return false;
}

void EntityCamera::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setShort("Countdown", static_cast<std::int16_t>(countdown));
    nbttagcompound->setBoolean("Activated", activated);
}

void EntityCamera::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::readEntityFromNBT(nbttagcompound);
    countdown = nbttagcompound->getShort("Countdown");
    activated = nbttagcompound->getBoolean("Activated");
    owner = nullptr;
}

} // namespace RevisionEngine
