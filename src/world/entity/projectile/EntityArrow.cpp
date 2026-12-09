#include "world/entity/projectile/EntityArrow.h"

#include "nbt/NBTTagCompound.h"
#include "world/level/block/Block.h"
#include "world/entity/DamageSource.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::AxisAlignedBB;
using RevisionEngine::util::MathHelper;
using RevisionEngine::util::MovingObjectPosition;
using RevisionEngine::util::Vec3D;

EntityArrow::EntityArrow(World* world, EntityLiving* shooter, float f) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inData(0), inGround(false), doesArrowBelongToPlayer(shooter != nullptr && dynamic_cast<EntityPlayer*>(shooter) != nullptr), arrowShake(0), shootingEntity(shooter), arrowCritical(false), fromEnchantedBow(false), ticksInGround(0), ticksInAir(0), damage(2.0), arrowKnockback(0)
{
    setSize(0.5f, 0.5f);
    texture = "";
    yOffset = 0.0f;
    if (shooter == nullptr)
    {
        return;
    }
    setLocationAndAngles(shooter->posX, shooter->posY + static_cast<double>(shooter->getEyeHeight()), shooter->posZ, shooter->rotationYaw, shooter->rotationPitch);
    posX -= MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    posY -= 0.10000000149011612;
    posZ -= MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * 0.16f;
    setPosition(posX, posY, posZ);
    yOffset = 0.0f;
    motionX = -MathHelper::sin((rotationYaw / 180.0f) * 3.141593f) * MathHelper::cos((rotationPitch / 180.0f) * 3.141593f);
    motionZ = MathHelper::cos((rotationYaw / 180.0f) * 3.141593f) * MathHelper::cos((rotationPitch / 180.0f) * 3.141593f);
    motionY = -MathHelper::sin((rotationPitch / 180.0f) * 3.141593f);
    setArrowHeading(motionX, motionY, motionZ, f * 1.5f, 1.0f);
}

EntityArrow::EntityArrow(World* world, double d, double d1, double d2, double d3, double d4, double d5) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inData(0), inGround(false), doesArrowBelongToPlayer(false), arrowShake(0), shootingEntity(nullptr), arrowCritical(false), fromEnchantedBow(false), ticksInGround(0), ticksInAir(0), damage(2.0), arrowKnockback(0)
{
    setSize(0.5f, 0.5f);
    texture = "";
    yOffset = 0.0f;
    setPosition(d, d1, d2);
    setArrowHeading(d3, d4, d5, 1.5f, 1.0f);
}

EntityArrow::EntityArrow(World* world) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inData(0), inGround(false), doesArrowBelongToPlayer(false), arrowShake(0), shootingEntity(nullptr), arrowCritical(false), fromEnchantedBow(false), ticksInGround(0), ticksInAir(0), damage(2.0), arrowKnockback(0)
{
    setSize(0.5f, 0.5f);
    texture = "";
    yOffset = 0.0f;
}

EntityArrow::EntityArrow(World* world, double d, double d1, double d2) : Entity(world), xTile(-1), yTile(-1), zTile(-1), inTile(0), inData(0), inGround(false), doesArrowBelongToPlayer(false), arrowShake(0), shootingEntity(nullptr), arrowCritical(false), fromEnchantedBow(false), ticksInGround(0), ticksInAir(0), damage(2.0), arrowKnockback(0)
{
    setSize(0.5f, 0.5f);
    texture = "";
    yOffset = 0.0f;
    setPosition(d, d1, d2);
}

const std::string EntityArrow::getEntityString()
{
    return "Arrow";
}

void EntityArrow::entityInit()
{
    // Entity declares entityInit pure virtual in our port and the base
    // constructor never dispatches it; the arrow has no data to watch.
}

void EntityArrow::setArrowHeading(double d, double d1, double d2, float f, float f1)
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
    prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, static_cast<double>(f3)) * 180.0) / 3.1415927410125732);
    ticksInGround = 0;
}

void EntityArrow::setVelocity(double d, double d1, double d2)
{
    motionX = d;
    motionY = d1;
    motionZ = d2;
    if (prevRotationPitch == 0.0f && prevRotationYaw == 0.0f)
    {
        float f = MathHelper::sqrt_double(d * d + d2 * d2);
        prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(d, d2) * 180.0) / 3.1415927410125732);
        prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, static_cast<double>(f)) * 180.0) / 3.1415927410125732);
        prevRotationPitch = rotationPitch;
        prevRotationYaw = rotationYaw;
        setLocationAndAngles(posX, posY, posZ, rotationYaw, rotationPitch);
        ticksInGround = 0;
    }
}

void EntityArrow::onUpdate()
{
    Entity::onUpdate();
    if (shootingEntity != nullptr)
    {
        bool shooterStillLive = false;
        const std::vector<Entity*>& entities = worldObj->loadedEntityList;
        for (std::size_t shooterIndex = 0; shooterIndex < entities.size(); shooterIndex++)
        {
            if (entities[shooterIndex] == shootingEntity)
            {
                shooterStillLive = !entities[shooterIndex]->isDead;
                break;
            }
        }
        shootingEntity = shooterStillLive ? shootingEntity : nullptr;
    }
    if (prevRotationPitch == 0.0f && prevRotationYaw == 0.0f)
    {
        float f = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
        prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(motionX, motionZ) * 180.0) / 3.1415927410125732);
        prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(motionY, static_cast<double>(f)) * 180.0) / 3.1415927410125732);
    }
    int i = worldObj->getBlockId(xTile, yTile, zTile);
    if (i > 0)
    {
        Block::blocksList[static_cast<std::size_t>(i)]->setBlockBoundsBasedOnState(worldObj, xTile, yTile, zTile);
        AxisAlignedBB* axisalignedbb = Block::blocksList[static_cast<std::size_t>(i)]->getCollisionBoundingBoxFromPool(worldObj, xTile, yTile, zTile);
        if (axisalignedbb != nullptr && axisalignedbb->isVecInside(*Vec3D::createVector(posX, posY, posZ)))
        {
            inGround = true;
        }
    }
    if (arrowShake > 0)
    {
        arrowShake--;
    }
    if (inGround)
    {
        int j = worldObj->getBlockId(xTile, yTile, zTile);
        int k = worldObj->getBlockMetadata(xTile, yTile, zTile);
        if (j != inTile || k != inData)
        {
            inGround = false;
            motionX *= rand->nextFloat() * 0.2f;
            motionY *= rand->nextFloat() * 0.2f;
            motionZ *= rand->nextFloat() * 0.2f;
            ticksInGround = 0;
            ticksInAir = 0;
            return;
        }
        ticksInGround++;
        if (ticksInGround == 1200)
        {
            setEntityDead();
        }
        return;
    }
    ticksInAir++;
    Vec3D* vec3d = Vec3D::createVector(posX, posY, posZ);
    Vec3D* vec3d1 = Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    // true: an arrow sticks into the continuation blocks past a finite border.
    MovingObjectPosition* movingobjectposition = worldObj->rayTraceBlocks_do_do(vec3d, vec3d1, false, true, false, true);
    vec3d = Vec3D::createVector(posX, posY, posZ);
    vec3d1 = Vec3D::createVector(posX + motionX, posY + motionY, posZ + motionZ);
    if (movingobjectposition != nullptr)
    {
        vec3d1 = Vec3D::createVector(movingobjectposition->hitVec->xCoord, movingobjectposition->hitVec->yCoord, movingobjectposition->hitVec->zCoord);
    }
    Entity* entity = nullptr;
    double d = 0.0;
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->addCoord(motionX, motionY, motionZ)->expand(1.0, 1.0, 1.0));
    for (std::size_t l = 0; l < list.size(); l++)
    {
        Entity* entity1 = list[l];
        if (!entity1->canBeCollidedWith() || (entity1 == shootingEntity && ticksInAir < 5))
        {
            continue;
        }
        float f5 = 0.3f;
        AxisAlignedBB* axisalignedbb1 = entity1->boundingBox->expand(f5, f5, f5);
        MovingObjectPosition* movingobjectposition1 = axisalignedbb1->calculateIntercept(*vec3d, *vec3d1);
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
        // The block hit is discarded in favour of the entity hit; freeing it
        // here keeps an aim-and-hit tick from leaking one position object.
        delete movingobjectposition;
        movingobjectposition = new MovingObjectPosition(entity);
    }
    if (movingobjectposition != nullptr)
    {
        if (movingobjectposition->entityHit != nullptr)
        {
            // A player who is blocking with a sword and facing the incoming
            // arrow deflects it: the projectile bounces away without damage,
            // matching Creative's effective invulnerability.
            bool deflected = false;
            EntityPlayer* blockingPlayer = dynamic_cast<EntityPlayer*>(movingobjectposition->entityHit);
            if (blockingPlayer != nullptr && blockingPlayer->isBlocking())
            {
                Vec3D* look = blockingPlayer->getLook(1.0f)->normalize();
                const double dx = posX - blockingPlayer->posX;
                const double dy = posY - (blockingPlayer->posY + static_cast<double>(blockingPlayer->getEyeHeight()));
                const double dz = posZ - blockingPlayer->posZ;
                const double distance = MathHelper::sqrt_double(dx * dx + dy * dy + dz * dz);
                if (distance > 1.0E-4)
                {
                    Vec3D* toArrow = Vec3D::createVector(dx / distance, dy / distance, dz / distance);
                    deflected = look->dotProduct(*toArrow) > 0.0;
                }
            }
            const bool betaFeature = BetaContent::isBetaWorld(worldObj);
            const bool noCritical = betaFeature || PocketContent::isPocketWorld(worldObj);
            float f1 = MathHelper::sqrt_double(motionX * motionX + motionY * motionY + motionZ * motionZ);
            int j1 = betaFeature ? 4 : static_cast<int>(std::ceil(static_cast<double>(f1) * damage));
            if (!noCritical && arrowCritical)
            {
                j1 += rand->nextInt(j1 / 2 + 2);
            }
            DamageSource* damagesource = nullptr;
            if (shootingEntity == nullptr)
            {
                damagesource = DamageSource::causeArrowDamage(this, this);
            }
            else
            {
                damagesource = DamageSource::causeArrowDamage(this, shootingEntity);
            }
            if (!deflected && !betaFeature && isBurning())
            {
                movingobjectposition->entityHit->setFire(5);
            }
            if (deflected)
            {
                // Parrying an arrow wears the sword, the same as a melee block.
                ItemStack* blockingItem = blockingPlayer->getCurrentEquippedItem();
                if (blockingItem != nullptr)
                {
                    blockingItem->damageItem(1, blockingPlayer);
                    if (blockingItem->stackSize <= 0)
                    {
                        blockingItem->onItemDestroyedByUse(blockingPlayer);
                        blockingPlayer->destroyCurrentEquippedItem();
                    }
                }
                motionX *= -0.10000000149011612;
                motionY *= -0.10000000149011612;
                motionZ *= -0.10000000149011612;
                rotationYaw += 180.0f;
                prevRotationYaw += 180.0f;
                arrowCritical = false;
                ticksInAir = 0;
                worldObj->playSoundAtEntity(this, betaFeature ? "random.drr" : "random.bowhit", 1.0f, 1.2f / (rand->nextFloat() * 0.2f + 0.9f));
            }
            else if (movingobjectposition->entityHit->attackEntityFrom(damagesource, j1))
            {
                if (dynamic_cast<EntityLiving*>(movingobjectposition->entityHit) != nullptr)
                {
                    static_cast<EntityLiving*>(movingobjectposition->entityHit)->arrowHitTempCounter++;
                    if (!betaFeature && arrowKnockback > 0)
                    {
                        float f7 = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
                        if (f7 > 0.0f)
                        {
                            movingobjectposition->entityHit->addVelocity((motionX * static_cast<double>(arrowKnockback) * 0.60000002384185791) / static_cast<double>(f7), 0.10000000000000001, (motionZ * static_cast<double>(arrowKnockback) * 0.60000002384185791) / static_cast<double>(f7));
                        }
                    }
                }
                worldObj->playSoundAtEntity(this, betaFeature ? "random.drr" : "random.bowhit", 1.0f, 1.2f / (rand->nextFloat() * 0.2f + 0.9f));
                // b1.8.1 removes the arrow here. The victim's arrow counter is
                // what keeps it visible, rendered stuck in its body by
                // RenderLiving without leaving a live projectile behind.
                setEntityDead();
                delete movingobjectposition;
                return;
            }
            else
            {
                motionX *= -0.10000000149011612;
                motionY *= -0.10000000149011612;
                motionZ *= -0.10000000149011612;
                rotationYaw += 180.0f;
                prevRotationYaw += 180.0f;
                ticksInAir = 0;
            }
        }
        else
        {
            xTile = movingobjectposition->blockX;
            yTile = movingobjectposition->blockY;
            zTile = movingobjectposition->blockZ;
            inTile = worldObj->getBlockId(xTile, yTile, zTile);
            inData = worldObj->getBlockMetadata(xTile, yTile, zTile);
            motionX = static_cast<float>(movingobjectposition->hitVec->xCoord - posX);
            motionY = static_cast<float>(movingobjectposition->hitVec->yCoord - posY);
            motionZ = static_cast<float>(movingobjectposition->hitVec->zCoord - posZ);
            float f2 = MathHelper::sqrt_double(motionX * motionX + motionY * motionY + motionZ * motionZ);
            posX -= (motionX / static_cast<double>(f2)) * 0.05000000074505806;
            posY -= (motionY / static_cast<double>(f2)) * 0.05000000074505806;
            posZ -= (motionZ / static_cast<double>(f2)) * 0.05000000074505806;
            worldObj->playSoundAtEntity(this, BetaContent::isBetaWorld(worldObj) ? "random.drr" : "random.bowhit", 1.0f, 1.2f / (rand->nextFloat() * 0.2f + 0.9f));
            inGround = true;
            arrowShake = 7;
            arrowCritical = false;
        }
    }
    delete movingobjectposition;
    if (arrowCritical && !BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj))
    {
        for (int i1 = 0; i1 < 4; i1++)
        {
            worldObj->spawnParticle("crit", posX + (motionX * static_cast<double>(i1)) / 4.0, posY + (motionY * static_cast<double>(i1)) / 4.0, posZ + (motionZ * static_cast<double>(i1)) / 4.0, -motionX, -motionY + 0.20000000000000001, -motionZ);
        }
    }
    posX += motionX;
    posY += motionY;
    posZ += motionZ;
    float f3 = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
    rotationYaw = static_cast<float>((std::atan2(motionX, motionZ) * 180.0) / 3.1415927410125732);
    for (rotationPitch = static_cast<float>((std::atan2(motionY, static_cast<double>(f3)) * 180.0) / 3.1415927410125732); rotationPitch - prevRotationPitch < -180.0f; prevRotationPitch -= 360.0f)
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
    float f4 = 0.99f;
    float f6 = 0.05f;
    if (isInWater())
    {
        for (int k1 = 0; k1 < 4; k1++)
        {
            float f8 = 0.25f;
            worldObj->spawnParticle("bubble", posX - motionX * static_cast<double>(f8), posY - motionY * static_cast<double>(f8), posZ - motionZ * static_cast<double>(f8), motionX, motionY, motionZ);
        }
        f4 = 0.8f;
    }
    motionX *= f4;
    motionY *= f4;
    motionZ *= f4;
    motionY -= f6;
    setPosition(posX, posY, posZ);
}

bool EntityArrow::attackEntityFrom(DamageSource* damagesource, int amount)
{
    (void)amount;
    if (dynamic_cast<EntityPlayer*>(damagesource->getSourceOfDamage()) != nullptr)
    {
        setEntityDead();
        return true;
    }
    return false;
}

void EntityArrow::onCollideWithPlayer(EntityPlayer* player)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    if (!inGround || !doesArrowBelongToPlayer || arrowShake > 0)
    {
        return;
    }

    // Creative can fire without owning arrows, but collecting one only removes
    // the arrow from the world; it must never enter the Creative inventory.
    const bool creative = player->capabilities != nullptr && player->capabilities->depleteBuckets;
    if (!creative && !player->inventory->addItemStackToInventory(new ItemStack(Item::arrow, 1)))
    {
        return;
    }

    worldObj->playSoundAtEntity(this, "random.pop", 0.2f, ((rand->nextFloat() - rand->nextFloat()) * 0.7f + 1.0f) * 2.0f);
    player->onItemPickup(this, 1);
    setEntityDead();
}

float EntityArrow::getShadowSize()
{
    return 0.0f;
}

EntityLiving* EntityArrow::getShootingEntity()
{
    return shootingEntity;
}

int EntityArrow::getArrowShake() const
{
    return arrowShake;
}

void EntityArrow::func_46024_b(double d)
{
    damage = d;
}

double EntityArrow::func_46025_l()
{
    return damage;
}

void EntityArrow::func_46023_b(int i)
{
    arrowKnockback = i;
}

void EntityArrow::writeEntityToNBT(nbt::NBTTagCompound* tag)
{
    tag->setShort("xTile", static_cast<std::int16_t>(xTile));
    tag->setShort("yTile", static_cast<std::int16_t>(yTile));
    tag->setShort("zTile", static_cast<std::int16_t>(zTile));
    tag->setByte("inTile", static_cast<std::int8_t>(inTile));
    tag->setByte("inData", static_cast<std::int8_t>(inData));
    tag->setByte("shake", static_cast<std::int8_t>(arrowShake));
    tag->setByte("inGround", static_cast<std::int8_t>(inGround ? 1 : 0));
    tag->setBoolean("player", doesArrowBelongToPlayer);
    tag->setDouble("damage", damage);
}

void EntityArrow::readEntityFromNBT(nbt::NBTTagCompound* tag)
{
    xTile = tag->getShort("xTile");
    yTile = tag->getShort("yTile");
    zTile = tag->getShort("zTile");
    inTile = tag->getByte("inTile") & 0xff;
    inData = tag->getByte("inData") & 0xff;
    arrowShake = tag->getByte("shake") & 0xff;
    inGround = tag->getByte("inGround") == 1;
    doesArrowBelongToPlayer = tag->getBoolean("player");
    if (tag->hasKey("damage"))
    {
        damage = tag->getDouble("damage");
    }
}

} // namespace RevisionEngine

