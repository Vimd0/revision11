#include "world/entity/projectile/EntityFireball.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/DamageSource.h"
#include "world/entity/EntityLiving.h"
#include "world/level/World.h"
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

EntityFireball::EntityFireball(World* world) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), shootingEntity(nullptr), ticksAlive(0), ticksInAir(0), accelerationX(0.0), accelerationY(0.0), accelerationZ(0.0)
{
    setSize(1.0f, 1.0f);
    texture = "";
}

EntityFireball::EntityFireball(World* world, double d, double d1, double d2, double d3, double d4, double d5) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), shootingEntity(nullptr), ticksAlive(0), ticksInAir(0), accelerationX(0.0), accelerationY(0.0), accelerationZ(0.0)
{
    setSize(1.0f, 1.0f);
    texture = "";
    setLocationAndAngles(d, d1, d2, rotationYaw, rotationPitch);
    setPosition(d, d1, d2);
    double d6 = MathHelper::sqrt_double(d3 * d3 + d4 * d4 + d5 * d5);
    if (d6 <= 0.0)
    {
        return;
    }
    accelerationX = (d3 / d6) * 0.10000000000000001;
    accelerationY = (d4 / d6) * 0.10000000000000001;
    accelerationZ = (d5 / d6) * 0.10000000000000001;
}

EntityFireball::EntityFireball(World* world, EntityLiving* entityliving, double d, double d1, double d2) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), shootingEntity(entityliving), ticksAlive(0), ticksInAir(0), accelerationX(0.0), accelerationY(0.0), accelerationZ(0.0)
{
    setSize(1.0f, 1.0f);
    texture = "";
    setLocationAndAngles(entityliving->posX, entityliving->posY, entityliving->posZ, entityliving->rotationYaw, entityliving->rotationPitch);
    setPosition(posX, posY, posZ);
    yOffset = 0.0f;
    motionX = motionY = motionZ = 0.0;
    d += rand->nextGaussian() * 0.40000000000000002;
    d1 += rand->nextGaussian() * 0.40000000000000002;
    d2 += rand->nextGaussian() * 0.40000000000000002;
    double d3 = MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2);
    accelerationX = (d / d3) * 0.10000000000000001;
    accelerationY = (d1 / d3) * 0.10000000000000001;
    accelerationZ = (d2 / d3) * 0.10000000000000001;
}

const std::string EntityFireball::getEntityString()
{
    return "Fireball";
}

void EntityFireball::entityInit()
{
    // Nothing to watch on the DataWatcher; the reference body is empty.
}

bool EntityFireball::isInRangeToRenderDist(double d)
{
    double d1 = boundingBox->getAverageEdgeLength() * 4.0;
    d1 *= 64.0;
    return d < d1 * d1;
}

void EntityFireball::onUpdate()
{
    Entity::onUpdate();
    if (shouldBurn())
    {
        setFire(1);
    }
    if (!worldObj->multiplayerWorld && (shootingEntity == nullptr || shootingEntity->isDead))
    {
        setEntityDead();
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
            ticksAlive = 0;
            ticksInAir = 0;
        }
        else
        {
            ticksAlive++;
            if (ticksAlive == 1200)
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
    MovingObjectPosition* movingobjectposition = worldObj->rayTraceBlocks(vec3d, vec3d1);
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
        for (std::size_t j = 0; j < list.size(); j++)
        {
            Entity* entity1 = list[j];
            if (!entity1->canBeCollidedWith() || entity1->isEntityEqual(shootingEntity))
            {
                continue;
            }
            float f2 = 0.3f;
            RevisionEngine::util::AxisAlignedBB* axisalignedbb = entity1->boundingBox->expand(f2, f2, f2);
            MovingObjectPosition* movingobjectposition1 = axisalignedbb->calculateIntercept(*vec3d, *vec3d1);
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
        onFireballImpact(movingobjectposition);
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
    float f1 = 0.95f;
    if (isInWater())
    {
        for (int k = 0; k < 4; k++)
        {
            float f3 = 0.25f;
            worldObj->spawnParticle("bubble", posX - motionX * static_cast<double>(f3), posY - motionY * static_cast<double>(f3), posZ - motionZ * static_cast<double>(f3), motionX, motionY, motionZ);
        }
        f1 = 0.8f;
    }
    motionX += accelerationX;
    motionY += accelerationY;
    motionZ += accelerationZ;
    motionX *= f1;
    motionY *= f1;
    motionZ *= f1;
    worldObj->spawnParticle(getTrailParticleName(), posX, posY + 0.5, posZ, 0.0, 0.0, 0.0);
    setPosition(posX, posY, posZ);
}

void EntityFireball::onFireballImpact(MovingObjectPosition* movingobjectposition)
{
    if (!worldObj->multiplayerWorld)
    {
        if (movingobjectposition->entityHit != nullptr)
        {
            movingobjectposition->entityHit->attackEntityFrom(DamageSource::causeFireballDamage(this, shootingEntity), 4);
        }
        worldObj->newExplosion(nullptr, posX, posY, posZ, 1.0f, true);
        setEntityDead();
    }
}

bool EntityFireball::attackEntityFrom(DamageSource* damagesource, int amount)
{
    (void)amount;
    setBeenAttacked();
    if (damagesource->getEntity() != nullptr)
    {
        RevisionEngine::util::Vec3D* vec3d = damagesource->getEntity()->getLookVec();
        if (vec3d != nullptr)
        {
            motionX = vec3d->xCoord;
            motionY = vec3d->yCoord;
            motionZ = vec3d->zCoord;
            accelerationX = motionX * 0.10000000000000001;
            accelerationY = motionY * 0.10000000000000001;
            accelerationZ = motionZ * 0.10000000000000001;
        }
        EntityLiving* entityliving = dynamic_cast<EntityLiving*>(damagesource->getEntity());
        if (entityliving != nullptr)
        {
            shootingEntity = entityliving;
        }
        return true;
    }
    return false;
}

bool EntityFireball::canBeCollidedWith()
{
    return true;
}

float EntityFireball::getCollisionBorderSize()
{
    return 1.0f;
}

std::string EntityFireball::getTrailParticleName() const
{
    return "smoke";
}

bool EntityFireball::shouldBurn() const
{
    return true;
}

float EntityFireball::getShadowSize()
{
    return 0.0f;
}

float EntityFireball::getEntityBrightness(float)
{
    return 1.0f;
}

int EntityFireball::getEntityBrightnessForRender(float)
{
    return 0xf000f0;
}

void EntityFireball::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("xTile", static_cast<std::int16_t>(xTile));
    nbttagcompound->setShort("yTile", static_cast<std::int16_t>(yTile));
    nbttagcompound->setShort("zTile", static_cast<std::int16_t>(zTile));
    nbttagcompound->setByte("inTile", static_cast<std::int8_t>(inTile));
    nbttagcompound->setByte("inGround", static_cast<std::int8_t>(inGround ? 1 : 0));
}

void EntityFireball::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    xTile = nbttagcompound->getShort("xTile");
    yTile = nbttagcompound->getShort("yTile");
    zTile = nbttagcompound->getShort("zTile");
    inTile = nbttagcompound->getByte("inTile") & 0xff;
    inGround = nbttagcompound->getByte("inGround") == 1;
}

} // namespace RevisionEngine

