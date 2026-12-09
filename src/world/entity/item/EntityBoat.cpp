#include "world/entity/item/EntityBoat.h"

#include <cmath>

#include "nbt/NBTTagCompound.h"
#include "world/level/block/Block.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

EntityBoat::EntityBoat(World* world) : Entity(world), boatPosRotationIncrements(0), boatX(0.0), boatY(0.0), boatZ(0.0), boatYaw(0.0), boatPitch(0.0), velocityX(0.0), velocityY(0.0), velocityZ(0.0)
{
    preventEntitySpawning = true;
    setSize(1.5f, 0.6f);
    yOffset = height / 2.0f;
    entityInit();
}

EntityBoat::EntityBoat(World* world, double d, double d1, double d2) : EntityBoat(world)
{
    setPosition(d, d1 + (double)yOffset, d2);
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    prevPosX = d;
    prevPosY = d1;
    prevPosZ = d2;
}

const std::string EntityBoat::getEntityString()
{
    return "Boat";
}

bool EntityBoat::canTriggerWalking()
{
    return false;
}

void EntityBoat::entityInit()
{
    dataWatcher->addObject(17, static_cast<std::int32_t>(0));
    dataWatcher->addObject(18, static_cast<std::int32_t>(1));
    dataWatcher->addObject(19, static_cast<std::int32_t>(0));
}

RevisionEngine::util::AxisAlignedBB* EntityBoat::getCollisionBox(Entity* entity)
{
    return entity->boundingBox;
}

RevisionEngine::util::AxisAlignedBB* EntityBoat::getBoundingBox()
{
    return boundingBox;
}

bool EntityBoat::canBePushed()
{
    return true;
}

double EntityBoat::getMountedYOffset()
{
    return (double)height * 0.0 - 0.30000001192092896;
}

bool EntityBoat::attackEntityFrom(DamageSource*, int i)
{
    if (worldObj->multiplayerWorld || isDead)
    {
        return true;
    }
    setForwardDirection(-getForwardDirection());
    setTimeSinceHit(10);
    setDamageTaken(getDamageTaken() + i * 10);
    setBeenAttacked();
    if (getDamageTaken() > 40)
    {
        if (riddenByEntity != nullptr)
        {
            riddenByEntity->mountEntity(this);
        }
        for (int j = 0; j < 3; j++)
        {
            dropItemWithOffset(Block::planks->blockID, 1, 0.0f);
        }
        for (int k = 0; k < 2; k++)
        {
            dropItemWithOffset(Item::stick->shiftedIndex, 1, 0.0f);
        }
        setEntityDead();
    }
    return true;
}

void EntityBoat::performHurtAnimation()
{
    setForwardDirection(-getForwardDirection());
    setTimeSinceHit(10);
    setDamageTaken(getDamageTaken() * 11);
}

bool EntityBoat::canBeCollidedWith()
{
    return !isDead;
}

void EntityBoat::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    boatX = d;
    boatY = d1;
    boatZ = d2;
    boatYaw = f;
    boatPitch = f1;
    boatPosRotationIncrements = i + 4;
    motionX = velocityX;
    motionY = velocityY;
    motionZ = velocityZ;
}

void EntityBoat::setVelocity(double d, double d1, double d2)
{
    velocityX = motionX = d;
    velocityY = motionY = d1;
    velocityZ = motionZ = d2;
}

void EntityBoat::onUpdate()
{
    Entity::onUpdate();
    if (getTimeSinceHit() > 0)
    {
        setTimeSinceHit(getTimeSinceHit() - 1);
    }
    if (getDamageTaken() > 0)
    {
        setDamageTaken(getDamageTaken() - 1);
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    int i = 5;
    double d = 0.0;
    for (int j = 0; j < i; j++)
    {
        double d2 = (boundingBox->minY + ((boundingBox->maxY - boundingBox->minY) * (double)(j + 0)) / (double)i) - 0.125;
        double d8 = (boundingBox->minY + ((boundingBox->maxY - boundingBox->minY) * (double)(j + 1)) / (double)i) - 0.125;
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(boundingBox->minX, d2, boundingBox->minZ, boundingBox->maxX, d8, boundingBox->maxZ);
        if (worldObj->isAABBInMaterial(axisalignedbb, Material::water))
        {
            d += 1.0 / (double)i;
        }
    }

    double d1 = std::sqrt(motionX * motionX + motionZ * motionZ);
    if (d1 > 0.14999999999999999)
    {
        double d3 = std::cos(((double)rotationYaw * 3.1415926535897931) / 180.0);
        double d9 = std::sin(((double)rotationYaw * 3.1415926535897931) / 180.0);
        for (int i1 = 0; (double)i1 < 1.0 + d1 * 60.0; i1++)
        {
            double d16 = rand->nextFloat() * 2.0f - 1.0f;
            double d19 = (double)(rand->nextInt(2) * 2 - 1) * 0.69999999999999996;
            if (rand->nextBoolean())
            {
                double d21 = (posX - d3 * d16 * 0.80000000000000004) + d9 * d19;
                double d23 = posZ - d9 * d16 * 0.80000000000000004 - d3 * d19;
                worldObj->spawnParticle("splash", d21, posY - 0.125, d23, motionX, motionY, motionZ);
            }
            else
            {
                double d22 = posX + d3 + d9 * d16 * 0.69999999999999996;
                double d24 = (posZ + d9) - d3 * d16 * 0.69999999999999996;
                worldObj->spawnParticle("splash", d22, posY - 0.125, d24, motionX, motionY, motionZ);
            }
        }
    }
    if (worldObj->multiplayerWorld)
    {
        if (boatPosRotationIncrements > 0)
        {
            double d4 = posX + (boatX - posX) / (double)boatPosRotationIncrements;
            double d10 = posY + (boatY - posY) / (double)boatPosRotationIncrements;
            double d13 = posZ + (boatZ - posZ) / (double)boatPosRotationIncrements;
            double d17;
            for (d17 = boatYaw - (double)rotationYaw; d17 < -180.0; d17 += 360.0)
        {
            }
            for (; d17 >= 180.0; d17 -= 360.0)
        {
            }
            rotationYaw += static_cast<float>(d17 / (double)boatPosRotationIncrements);
            rotationPitch += static_cast<float>((boatPitch - (double)rotationPitch) / (double)boatPosRotationIncrements);
            boatPosRotationIncrements--;
            setPosition(d4, d10, d13);
            setRotation(rotationYaw, rotationPitch);
        }
        else
        {
            double d5 = posX + motionX;
            double d11 = posY + motionY;
            double d14 = posZ + motionZ;
            setPosition(d5, d11, d14);
            if (onGround)
            {
                motionX *= 0.5;
                motionY *= 0.5;
                motionZ *= 0.5;
            }
            motionX *= 0.99000000953674316;
            motionY *= 0.94999998807907104;
            motionZ *= 0.99000000953674316;
        }
        return;
    }
    if (d < 1.0)
    {
        double d6 = d * 2.0 - 1.0;
        motionY += 0.039999999105930328 * d6;
    }
    else
    {
        if (motionY < 0.0)
        {
            motionY /= 2.0;
        }
        motionY += 0.0070000002160668373;
    }
    if (riddenByEntity != nullptr)
    {
        motionX += riddenByEntity->motionX * 0.20000000000000001;
        motionZ += riddenByEntity->motionZ * 0.20000000000000001;
    }
    double d7 = 0.40000000000000002;
    if (motionX < -d7)
    {
        motionX = -d7;
    }
    if (motionX > d7)
    {
        motionX = d7;
    }
    if (motionZ < -d7)
    {
        motionZ = -d7;
    }
    if (motionZ > d7)
    {
        motionZ = d7;
    }
    if (onGround)
    {
        motionX *= 0.5;
        motionY *= 0.5;
        motionZ *= 0.5;
    }
    moveEntity(motionX, motionY, motionZ);
    if (isCollidedHorizontally && d1 > 0.20000000000000001)
    {
        if (!worldObj->multiplayerWorld)
        {
            setEntityDead();
            for (int k = 0; k < 3; k++)
            {
                dropItemWithOffset(Block::planks->blockID, 1, 0.0f);
            }
            for (int l = 0; l < 2; l++)
            {
                dropItemWithOffset(Item::stick->shiftedIndex, 1, 0.0f);
            }
        }
    }
    else
    {
        motionX *= 0.99000000953674316;
        motionY *= 0.94999998807907104;
        motionZ *= 0.99000000953674316;
    }
    rotationPitch = 0.0f;
    double d12 = rotationYaw;
    double d15 = prevPosX - posX;
    double d18 = prevPosZ - posZ;
    if (d15 * d15 + d18 * d18 > 0.001)
    {
        d12 = (std::atan2(d18, d15) * 180.0) / 3.1415926535897931;
    }
    double d20;
    for (d20 = d12 - (double)rotationYaw; d20 >= 180.0; d20 -= 360.0)
    {
    }
    for (; d20 < -180.0; d20 += 360.0)
    {
    }
    if (d20 > 20.0)
    {
        d20 = 20.0;
    }
    if (d20 < -20.0)
    {
        d20 = -20.0;
    }
    rotationYaw += static_cast<float>(d20);
    setRotation(rotationYaw, rotationPitch);
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->expand(0.20000000298023224, 0.0, 0.20000000298023224));
    if (!list.empty())
    {
        for (std::size_t j1 = 0; j1 < list.size(); j1++)
        {
            Entity* entity = list[j1];
            if (entity != riddenByEntity && entity->canBePushed() && dynamic_cast<EntityBoat*>(entity) != nullptr)
            {
                entity->applyEntityCollision(this);
            }
        }
    }
    for (int k1 = 0; k1 < 4; k1++)
    {
        int l1 = RevisionEngine::util::MathHelper::floor_double(posX + ((double)(k1 % 2) - 0.5) * 0.80000000000000004);
        int i2 = RevisionEngine::util::MathHelper::floor_double(posY);
        int j2 = RevisionEngine::util::MathHelper::floor_double(posZ + ((double)(k1 / 2) - 0.5) * 0.80000000000000004);
        if (worldObj->getBlockId(l1, i2, j2) == Block::snow->blockID)
        {
            worldObj->setBlockWithNotify(l1, i2, j2, 0);
        }
    }

    if (riddenByEntity != nullptr && riddenByEntity->isDead)
    {
        riddenByEntity = nullptr;
    }
}

void EntityBoat::updateRiderPosition()
{
    if (riddenByEntity == nullptr)
    {
        return;
    }
    double d = std::cos(((double)rotationYaw * 3.1415926535897931) / 180.0) * 0.40000000000000002;
    double d1 = std::sin(((double)rotationYaw * 3.1415926535897931) / 180.0) * 0.40000000000000002;
    riddenByEntity->setPosition(posX + d, posY + getMountedYOffset() + riddenByEntity->getYOffset(), posZ + d1);
}

void EntityBoat::writeEntityToNBT(nbt::NBTTagCompound*)
{
}

void EntityBoat::readEntityFromNBT(nbt::NBTTagCompound*)
{
}

float EntityBoat::getShadowSize()
{
    return 0.0f;
}

bool EntityBoat::interact(EntityPlayer* entityplayer)
{
    if (riddenByEntity != nullptr && dynamic_cast<EntityPlayer*>(riddenByEntity) != nullptr && riddenByEntity != entityplayer)
    {
        return true;
    }
    if (!worldObj->multiplayerWorld)
    {
        entityplayer->mountEntity(this);
    }
    return true;
}

void EntityBoat::setDamageTaken(int i)
{
    dataWatcher->updateObject(19, static_cast<std::int32_t>(i));
}

int EntityBoat::getDamageTaken()
{
    return dataWatcher->getWatchableObjectInt(19);
}

void EntityBoat::setTimeSinceHit(int i)
{
    dataWatcher->updateObject(17, static_cast<std::int32_t>(i));
}

int EntityBoat::getTimeSinceHit()
{
    return dataWatcher->getWatchableObjectInt(17);
}

void EntityBoat::setForwardDirection(int i)
{
    dataWatcher->updateObject(18, static_cast<std::int32_t>(i));
}

int EntityBoat::getForwardDirection()
{
    return dataWatcher->getWatchableObjectInt(18);
}

} // namespace RevisionEngine

