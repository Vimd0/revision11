#include "entity/EntityFishHook.h"

#include "nbt/NBTTagCompound.h"
#include "entity/Entity.h"
#include "entity/EntityDamageSourceIndirect.h"
#include "entity/EntityItem.h"
#include "entity/EntityLiving.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "stats/StatList.h"
#include "world/World.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Random.h"
#include "util/Vec3D.h"

#include <cmath>
#include <cstddef>
#include <vector>

namespace RevisionEngine
{

EntityFishHook::EntityFishHook(World* world) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), shake(0), ticksInGround(0), ticksInAir(0), ticksCatchable(0), bobber(nullptr), fishPosRotationIncrements(0), fishX(0.0), fishY(0.0), fishZ(0.0), fishYaw(0.0), fishPitch(0.0), velocityX(0.0), velocityY(0.0), velocityZ(0.0), angler(nullptr)
{
    texture = "";
    setSize(0.25f, 0.25f);
    ignoreFrustumCheck = true;
}

EntityFishHook::EntityFishHook(World* world, double d, double d1, double d2)
    : EntityFishHook(world)
{
    setPosition(d, d1, d2);
    ignoreFrustumCheck = true;
}

EntityFishHook::EntityFishHook(World* world, EntityPlayer* entityplayer) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inGround(false), shake(0), ticksInGround(0), ticksInAir(0), ticksCatchable(0), bobber(nullptr), fishPosRotationIncrements(0), fishX(0.0), fishY(0.0), fishZ(0.0), fishYaw(0.0), fishPitch(0.0), velocityX(0.0), velocityY(0.0), velocityZ(0.0), angler(entityplayer)
{
    texture = "";
    ignoreFrustumCheck = true;
    angler->fishEntity = this;
    setSize(0.25f, 0.25f);
    setLocationAndAngles(entityplayer->posX, (entityplayer->posY + 1.6200000000000001) - static_cast<double>(entityplayer->yOffset), entityplayer->posZ, entityplayer->rotationYaw, entityplayer->rotationPitch);
    posX -= RevisionEngine::util::MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    posY -= 0.10000000149011612;
    posZ -= RevisionEngine::util::MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    setPosition(posX, posY, posZ);
    yOffset = 0.0f;
    float f = 0.4f;
    motionX = -RevisionEngine::util::MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f;
    motionZ = RevisionEngine::util::MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((rotationPitch / 180.0f) * 3.141593f) * f;
    motionY = -RevisionEngine::util::MathHelper::sin((rotationPitch / 180.0f) * 3.141593f) * f;
    calculateVelocity(motionX, motionY, motionZ, 1.5f, 1.0f);
}

void EntityFishHook::entityInit()
{
    // The 1.1 bobber registers no data watchers (the field_45933_d watch in
    // later versions is not part of the 1.1 reference).
}

bool EntityFishHook::isInRangeToRenderDist(double d)
{
    double d1 = boundingBox->getAverageEdgeLength() * 4.0;
    d1 *= 64.0;
    return d < d1 * d1;
}

void EntityFishHook::calculateVelocity(double d, double d1, double d2, float f, float f1)
{
    float f2 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2);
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
    float f3 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2);
    prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(d, d2) * 180.0) / 3.1415927410125732);
    prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, f3) * 180.0) / 3.1415927410125732);
    ticksInGround = 0;
}

void EntityFishHook::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    fishX = d;
    fishY = d1;
    fishZ = d2;
    fishYaw = f;
    fishPitch = f1;
    fishPosRotationIncrements = i;
    motionX = velocityX;
    motionY = velocityY;
    motionZ = velocityZ;
}

void EntityFishHook::setVelocity(double d, double d1, double d2)
{
    velocityX = motionX = d;
    velocityY = motionY = d1;
    velocityZ = motionZ = d2;
}

void EntityFishHook::onUpdate()
{
    Entity::onUpdate();
    if (fishPosRotationIncrements > 0)
    {
        double d = posX + (fishX - posX) / static_cast<double>(fishPosRotationIncrements);
        double d1 = posY + (fishY - posY) / static_cast<double>(fishPosRotationIncrements);
        double d2 = posZ + (fishZ - posZ) / static_cast<double>(fishPosRotationIncrements);
        double d4;
        for (d4 = fishYaw - static_cast<double>(rotationYaw); d4 < -180.0; d4 += 360.0)
        {
        }
        for (; d4 >= 180.0; d4 -= 360.0)
        {
        }
        rotationYaw += static_cast<float>(d4 / static_cast<double>(fishPosRotationIncrements));
        rotationPitch += static_cast<float>((fishPitch - static_cast<double>(rotationPitch)) / static_cast<double>(fishPosRotationIncrements));
        fishPosRotationIncrements--;
        setPosition(d, d1, d2);
        setRotation(rotationYaw, rotationPitch);
        return;
    }
    if (!worldObj->multiplayerWorld)
    {
        if (angler == nullptr)
        {
            setEntityDead();
            return;
        }
        ItemStack* itemstack = angler->getCurrentEquippedItem();
        if (angler->isDead || !angler->isEntityAlive() || itemstack == nullptr || itemstack->getItem() != Item::fishingRod || getDistanceSqToEntity(angler) > 1024.0)
        {
            setEntityDead();
            angler->fishEntity = nullptr;
            return;
        }
        if (bobber != nullptr)
        {
            if (bobber->isDead)
            {
                bobber = nullptr;
            }
            else
            {
                posX = bobber->posX;
                posY = bobber->boundingBox->minY + static_cast<double>(bobber->height) * 0.80000000000000004;
                posZ = bobber->posZ;
                return;
            }
        }
    }
    if (shake > 0)
    {
        shake--;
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
    RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(posX, posY, posZ);
    RevisionEngine::util::Vec3D* vec3d1 = RevisionEngine::util::Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    RevisionEngine::util::MovingObjectPosition* movingobjectposition = worldObj->rayTraceBlocks(vec3d, vec3d1);
    vec3d = RevisionEngine::util::Vec3D::createVector(posX, posY, posZ);
    vec3d1 = RevisionEngine::util::Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    if (movingobjectposition != nullptr)
    {
        vec3d1 = RevisionEngine::util::Vec3D::createVector(movingobjectposition->hitVec->xCoord, movingobjectposition->hitVec->yCoord, movingobjectposition->hitVec->zCoord);
    }
    Entity* entity = nullptr;
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->addCoord(motionX, motionY, motionZ)->expand(1.0, 1.0, 1.0));
    double d3 = 0.0;
    for (std::size_t j = 0; j < list.size(); j++)
    {
        Entity* entity1 = list[j];
        if (!entity1->canBeCollidedWith() || (entity1 == angler && ticksInAir < 5))
        {
            continue;
        }
        float f2 = 0.3f;
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = entity1->boundingBox->expand(f2, f2, f2);
        RevisionEngine::util::MovingObjectPosition* movingobjectposition1 = axisalignedbb->calculateIntercept(*vec3d, *vec3d1);
        if (movingobjectposition1 == nullptr)
        {
            continue;
        }
        double d6 = vec3d->distanceTo(*movingobjectposition1->hitVec);
        if (d6 < d3 || d3 == 0.0)
        {
            entity = entity1;
            d3 = d6;
        }
    }
    if (entity != nullptr)
    {
        movingobjectposition = new RevisionEngine::util::MovingObjectPosition(entity);
    }
    if (movingobjectposition != nullptr)
    {
        if (movingobjectposition->entityHit != nullptr)
        {
            if (movingobjectposition->entityHit->attackEntityFrom((new EntityDamageSourceIndirect("thrown", this, angler))->setProjectile(), 0))
            {
                bobber = movingobjectposition->entityHit;
            }
        }
        else
        {
            inGround = true;
        }
    }
    if (inGround)
    {
        return;
    }
    moveEntity(motionX, motionY, motionZ);
    float f = RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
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
    float f1 = 0.92f;
    if (onGround || isCollidedHorizontally)
    {
        f1 = 0.5f;
    }
    int k = 5;
    double d5 = 0.0;
    for (int l = 0; l < k; l++)
    {
        double d8 = ((boundingBox->minY + ((boundingBox->maxY - boundingBox->minY) * static_cast<double>(l + 0)) / static_cast<double>(k)) - 0.125) + 0.125;
        double d9 = ((boundingBox->minY + ((boundingBox->maxY - boundingBox->minY) * static_cast<double>(l + 1)) / static_cast<double>(k)) - 0.125) + 0.125;
        RevisionEngine::util::AxisAlignedBB* axisalignedbb1 = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(boundingBox->minX, d8, boundingBox->minZ, boundingBox->maxX, d9, boundingBox->maxZ);
        if (worldObj->isAABBInMaterial(axisalignedbb1, Material::water))
        {
            d5 += 1.0 / static_cast<double>(k);
        }
    }
    if (d5 > 0.0)
    {
        if (ticksCatchable > 0)
        {
            ticksCatchable--;
        }
        else
        {
            int c = 0x01F4;
            if (worldObj->canLightningStrikeAt(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY) + 1, RevisionEngine::util::MathHelper::floor_double(posZ)))
            {
                c = 0x012C;
            }
            if (rand->nextInt(c) == 0)
            {
                ticksCatchable = rand->nextInt(30) + 10;
                motionY -= 0.20000000298023224;
                worldObj->playSoundAtEntity(this, "random.splash", 0.25f, 1.0f + (rand->nextFloat() - rand->nextFloat()) * 0.4f);
                float f3 = static_cast<float>(RevisionEngine::util::MathHelper::floor_double(boundingBox->minY));
                for (int i1 = 0; static_cast<float>(i1) < 1.0f + width * 20.0f; i1++)
                {
                    float f4 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                    float f6 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                    worldObj->spawnParticle("bubble", posX + static_cast<double>(f4), static_cast<double>(f3) + 1.0f, posZ + static_cast<double>(f6), motionX, motionY - static_cast<double>(rand->nextFloat() * 0.2f), motionZ);
                }
                for (int j1 = 0; static_cast<float>(j1) < 1.0f + width * 20.0f; j1++)
                {
                    float f5 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                    float f7 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                    worldObj->spawnParticle("splash", posX + static_cast<double>(f5), static_cast<double>(f3) + 1.0f, posZ + static_cast<double>(f7), motionX, motionY, motionZ);
                }
            }
        }
    }
    if (ticksCatchable > 0)
    {
        motionY -= static_cast<double>(rand->nextFloat() * rand->nextFloat() * rand->nextFloat()) * 0.20000000000000001;
    }
    double d7 = d5 * 2.0 - 1.0;
    motionY += 0.039999999105930328 * d7;
    if (d5 > 0.0)
    {
        f1 = static_cast<float>(static_cast<double>(f1) * 0.90000000000000002);
        motionY *= 0.80000000000000004;
    }
    motionX *= f1;
    motionY *= f1;
    motionZ *= f1;
    setPosition(posX, posY, posZ);
}

float EntityFishHook::getShadowSize()
{
    return 0.0f;
}

int EntityFishHook::catchFish()
{
    int byte0 = 0;
    if (bobber != nullptr)
    {
        double d = angler->posX - posX;
        double d2 = angler->posY - posY;
        double d4 = angler->posZ - posZ;
        double d6 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2 + d4 * d4);
        double d8 = 0.10000000000000001;
        bobber->motionX += d * d8;
        bobber->motionY += d2 * d8 + static_cast<double>(RevisionEngine::util::MathHelper::sqrt_double(d6)) * 0.080000000000000002;
        bobber->motionZ += d4 * d8;
        byte0 = 3;
    }
    else if (ticksCatchable > 0)
    {
        EntityItem* entityitem = new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::fishRaw));
        double d1 = angler->posX - posX;
        double d3 = angler->posY - posY;
        double d5 = angler->posZ - posZ;
        double d7 = RevisionEngine::util::MathHelper::sqrt_double(d1 * d1 + d3 * d3 + d5 * d5);
        double d9 = 0.10000000000000001;
        entityitem->motionX = d1 * d9;
        entityitem->motionY = d3 * d9 + static_cast<double>(RevisionEngine::util::MathHelper::sqrt_double(d7)) * 0.080000000000000002;
        entityitem->motionZ = d5 * d9;
        worldObj->spawnEntityInWorld(entityitem);
        angler->addStat(StatList::fishCaughtStat, 1);
        byte0 = 1;
    }
    if (inGround)
    {
        byte0 = 2;
    }
    setEntityDead();
    angler->fishEntity = nullptr;
    return byte0;
}

void EntityFishHook::writeEntityToNBT(nbt::NBTTagCompound* tag)
{
    tag->setShort("xTile", static_cast<std::int16_t>(xTile));
    tag->setShort("yTile", static_cast<std::int16_t>(yTile));
    tag->setShort("zTile", static_cast<std::int16_t>(zTile));
    tag->setByte("inTile", static_cast<std::int8_t>(inTile));
    tag->setByte("shake", static_cast<std::int8_t>(shake));
    tag->setByte("inGround", static_cast<std::int8_t>(inGround ? 1 : 0));
}

void EntityFishHook::readEntityFromNBT(nbt::NBTTagCompound* tag)
{
    xTile = tag->getShort("xTile");
    yTile = tag->getShort("yTile");
    zTile = tag->getShort("zTile");
    inTile = tag->getByte("inTile") & 0xff;
    shake = tag->getByte("shake") & 0xff;
    inGround = tag->getByte("inGround") == 1;
}

EntityPlayer* EntityFishHook::getAngler() const
{
    return angler;
}

} // namespace RevisionEngine