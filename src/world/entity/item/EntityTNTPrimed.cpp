#include "world/entity/item/EntityTNTPrimed.h"

#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityTNTPrimed::EntityTNTPrimed(World* world) : Entity(world), fuse(0)
{
    preventEntitySpawning = true;
    setSize(0.98f, 0.98f);
    yOffset = height / 2.0f;
}

EntityTNTPrimed::EntityTNTPrimed(World* world, double x, double y, double z) : Entity(world), fuse(80)
{
    preventEntitySpawning = true;
    setSize(0.98f, 0.98f);
    yOffset = height / 2.0f;
    setPosition(x, y, z);
    float f = (float)(rand->nextDouble() * 3.1415927410125732 * 2.0);
    motionX = -MathHelper::sin((f * 3.141593f) / 180.0f) * 0.02f;
    motionY = 0.2;
    motionZ = -MathHelper::cos((f * 3.141593f) / 180.0f) * 0.02f;
    prevPosX = x;
    prevPosY = y;
    prevPosZ = z;
}

const std::string EntityTNTPrimed::getEntityString()
{
    return "PrimedTnt";
}

void EntityTNTPrimed::entityInit()
{
}

bool EntityTNTPrimed::canTriggerWalking()
{
    return false;
}

void EntityTNTPrimed::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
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
    if (fuse-- <= 0)
    {
        if (!worldObj->multiplayerWorld)
        {
            setEntityDead();
            explode();
        }
        else
        {
            setEntityDead();
        }
    }
    else
    {
        worldObj->spawnParticle("smoke", posX, posY + 0.5, posZ, 0.0, 0.0, 0.0);
    }
}

void EntityTNTPrimed::explode()
{
    float f = 4.0f;
    worldObj->createExplosion(nullptr, posX, posY, posZ, f);
}

bool EntityTNTPrimed::canBeCollidedWith()
{
    return !isDead;
}

float EntityTNTPrimed::getShadowSize()
{
    return 0.0f;
}

void EntityTNTPrimed::onKillCommand()
{
    fuse = 0;
}

void EntityTNTPrimed::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setByte("Fuse", (std::int8_t)fuse);
}

void EntityTNTPrimed::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    fuse = nbttagcompound->getByte("Fuse");
}

} // namespace RevisionEngine

