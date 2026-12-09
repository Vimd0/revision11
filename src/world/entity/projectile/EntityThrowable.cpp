#include "world/entity/projectile/EntityThrowable.h"

#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;
using RevisionEngine::util::MovingObjectPosition;
using RevisionEngine::util::Vec3D;

EntityThrowable::EntityThrowable(World* world) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), throwableShake(0), throwingEntity(nullptr), ticksInGround(0), ticksInAir(0)
{
    setSize(0.25f, 0.25f);
}

EntityThrowable::EntityThrowable(World* world, EntityLiving* entityliving) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), throwableShake(0), throwingEntity(entityliving), ticksInGround(0), ticksInAir(0)
{
    setSize(0.25f, 0.25f);
    setLocationAndAngles(entityliving->posX, entityliving->posY + static_cast<double>(entityliving->getEyeHeight()), entityliving->posZ, entityliving->rotationYaw, entityliving->rotationPitch);
    posX -= MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    posY -= 0.10000000149011612;
    posZ -= MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    setPosition(posX, posY, posZ);
    yOffset = 0.0f;
}

void EntityThrowable::launch()
{
    // A player's throw follows the pick direction (the freeform touch point, or the normal look vector).
    // Other throwers keep the head-angle launch and their up-angle offset.
    if (EntityPlayer* player = dynamic_cast<EntityPlayer*>(throwingEntity))
    {
        setThrowableHeading(player->aimX, player->aimY, player->aimZ, func_40077_c(), 1.0f);
        return;
    }
    float f = 0.4f;
    motionX = -MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f;
    motionZ = MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f;
    motionY = -MathHelper::sin(((rotationPitch + func_40074_d()) / 180.0f) * 3.141593f) * f;
    setThrowableHeading(motionX, motionY, motionZ, func_40077_c(), 1.0f);
}

EntityThrowable::EntityThrowable(World* world, double d, double d1, double d2) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), throwableShake(0), throwingEntity(nullptr), ticksInGround(0), ticksInAir(0)
{
    setSize(0.25f, 0.25f);
    setPosition(d, d1, d2);
    yOffset = 0.0f;
}

void EntityThrowable::entityInit()
{
}

bool EntityThrowable::isInRangeToRenderDist(double d)
{
    double d1 = boundingBox->getAverageEdgeLength() * 4.0;
    d1 *= 64.0;
    return d < d1 * d1;
}

float EntityThrowable::func_40077_c()
{
    return 1.5f;
}

float EntityThrowable::func_40074_d()
{
    return 0.0f;
}

void EntityThrowable::setThrowableHeading(double d, double d1, double d2, float f, float f1)
{
    float f2 = MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2);
    d /= f2;
    d1 /= f2;
    d2 /= f2;
    d += rand->nextGaussian() * 0.0074999998323619366 * static_cast<double>(f1);
    d1 += rand->nextGaussian() * 0.0074999998323619366 * static_cast<double>(f1);
    d2 += rand->nextGaussian() * 0.0074999998323619366 * static_cast<double>(f1);
    d *= f;
    d1 *= f;
    d2 *= f;
    motionX = d;
    motionY = d1;
    motionZ = d2;
    float f3 = MathHelper::sqrt_double(d * d + d2 * d2);
    prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(d, d2) * 180.0) / 3.1415927410125732);
    prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, f3) * 180.0) / 3.1415927410125732);
    ticksInGround = 0;
}

void EntityThrowable::setVelocity(double d, double d1, double d2)
{
    motionX = d;
    motionY = d1;
    motionZ = d2;
    if (prevRotationPitch == 0.0f && prevRotationYaw == 0.0f)
    {
        float f = MathHelper::sqrt_double(d * d + d2 * d2);
        prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(d, d2) * 180.0) / 3.1415927410125732);
        prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, f) * 180.0) / 3.1415927410125732);
    }
}

void EntityThrowable::onUpdate()
{
    lastTickPosX = posX;
    lastTickPosY = posY;
    lastTickPosZ = posZ;
    Entity::onUpdate();
    if (throwableShake > 0)
    {
        throwableShake--;
    }
    if (inGround)
    {
        int i = worldObj->getBlockId(xTile, yTile, zTile);
        if (i != inTile)
        {
            inGround = false;
            motionX *= rand->nextFloat() * 0.2f;
            motionY *= rand->nextFloat() * 0.2f;
            motionZ *= rand->nextFloat() * 0.2f;
            ticksInGround = 0;
            ticksInAir = 0;
        }
        else
        {
            ticksInGround++;
            if (ticksInGround == 1200)
            {
                setEntityDead();
            }
            return;
        }
    }
    else
    {
        ticksInAir++;
    }
    Vec3D* vec3d = Vec3D::createVector(posX, posY, posZ);
    Vec3D* vec3d1 = Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    MovingObjectPosition* movingobjectposition = worldObj->rayTraceBlocks(vec3d, vec3d1, collidesWithBorderContinuation());
    vec3d = Vec3D::createVector(posX, posY, posZ);
    vec3d1 = Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    if (movingobjectposition != nullptr)
    {
        vec3d1 = Vec3D::createVector(movingobjectposition->hitVec->xCoord, movingobjectposition->hitVec->yCoord, movingobjectposition->hitVec->zCoord);
    }
    if (!worldObj->multiplayerWorld)
    {
        Entity* entity = nullptr;
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->addCoord(motionX, motionY, motionZ)->expand(1.0, 1.0, 1.0));
        double d = 0.0;
        for (std::size_t k = 0; k < list.size(); k++)
        {
            Entity* entity1 = list[k];
            if (!entity1->canBeCollidedWith() || (entity1 == throwingEntity && ticksInAir < 5))
            {
                continue;
            }
            float f4 = 0.3f;
            RevisionEngine::util::AxisAlignedBB* axisalignedbb = entity1->boundingBox->expand(f4, f4, f4);            MovingObjectPosition* movingobjectposition1 = axisalignedbb->calculateIntercept(*vec3d, *vec3d1);
            if (movingobjectposition1 == nullptr)
            {
                continue;
            }
            double d1 = vec3d->distanceTo(*movingobjectposition1->hitVec);
            if (d1 < d || d == 0.0)
            {
                entity = entity1;
                d = d1;
            }
        }
        if (entity != nullptr)
        {
            movingobjectposition = new MovingObjectPosition(entity);
        }
    }
    if (movingobjectposition != nullptr)
    {
        onThrowableCollision(movingobjectposition);
    }
    posX += motionX;
    posY += motionY;
    posZ += motionZ;
    float f = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
    rotationYaw = static_cast<float>((std::atan2(motionX, motionZ) * 180.0) / 3.1415927410125732);
    for (rotationPitch = static_cast<float>((std::atan2(motionY, f) * 180.0) / 3.1415927410125732); rotationPitch - prevRotationPitch < -180.0f; prevRotationPitch -= 360.0f)
    {
    }
    for (; rotationPitch - prevRotationPitch >= 180.0f; prevRotationPitch += 360.0f)
    {
    }
    for (; rotationYaw - prevRotationYaw < -180.0f; prevRotationYaw -= 360.0f)
    {
    }
    for (; rotationYaw - prevRotationYaw >= 180.0f; prevRotationYaw += 360.0f)
    {
    }
    rotationPitch = prevRotationPitch + (rotationPitch - prevRotationPitch) * 0.2f;
    rotationYaw = prevRotationYaw + (rotationYaw - prevRotationYaw) * 0.2f;
    float f1 = 0.99f;
    float f2 = func_40075_e();
    if (isInWater())
    {
        for (int j = 0; j < 4; j++)
        {
            float f3 = 0.25f;
            worldObj->spawnParticle("bubble", posX - motionX * static_cast<double>(f3), posY - motionY * static_cast<double>(f3), posZ - motionZ * static_cast<double>(f3), motionX, motionY, motionZ);
        }
        f1 = 0.8f;
    }
    motionX *= f1;
    motionY *= f1;
    motionZ *= f1;
    motionY -= f2;
    setPosition(posX, posY, posZ);
}

float EntityThrowable::func_40075_e()
{
    return 0.03f;
}

void EntityThrowable::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("xTile", static_cast<std::int16_t>(xTile));
    nbttagcompound->setShort("yTile", static_cast<std::int16_t>(yTile));
    nbttagcompound->setShort("zTile", static_cast<std::int16_t>(zTile));
    nbttagcompound->setByte("inTile", static_cast<std::int8_t>(inTile));
    nbttagcompound->setByte("shake", static_cast<std::int8_t>(throwableShake));
    nbttagcompound->setByte("inGround", static_cast<std::int8_t>(inGround ? 1 : 0));
}

void EntityThrowable::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    xTile = nbttagcompound->getShort("xTile");
    yTile = nbttagcompound->getShort("yTile");
    zTile = nbttagcompound->getShort("zTile");
    inTile = nbttagcompound->getByte("inTile") & 0xff;
    throwableShake = nbttagcompound->getByte("shake") & 0xff;
    inGround = nbttagcompound->getByte("inGround") == 1;
}

void EntityThrowable::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    (void)entityplayer;
}

float EntityThrowable::getShadowSize()
{
    return 0.0f;
}

} // namespace RevisionEngine
