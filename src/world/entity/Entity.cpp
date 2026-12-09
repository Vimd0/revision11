#include "world/entity/Entity.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFluid.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/EntityLiving.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/StepSound.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagDouble.h"
#include "nbt/NBTTagFloat.h"
#include "nbt/NBTTagList.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <string>
#include <vector>

namespace RevisionEngine
{

int Entity::nextEntityID = 0;

Entity::Entity(World* world) : boundingBox(RevisionEngine::util::AxisAlignedBB::getBoundingBox(0.0, 0.0, 0.0, 0.0, 0.0, 0.0)), rand(new RevisionEngine::util::Random()), dataWatcher(new DataWatcher())
{
    entityId = nextEntityID++;
    invulnerable = false;
    prevPosX = 0.0;
    prevPosY = 0.0;
    prevPosZ = 0.0;
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    rotationYaw = 0.0f;
    rotationPitch = 0.0f;
    prevRotationYaw = 0.0f;
    prevRotationPitch = 0.0f;
    lastTickPosX = 0.0;
    lastTickPosY = 0.0;
    lastTickPosZ = 0.0;
    isCollidedHorizontally = false;
    isCollidedVertically = false;
    isInWeb = false;
    renderDistanceWeight = 1.0;
    preventEntitySpawning = false;
    riddenByEntity = nullptr;
    ridingEntity = nullptr;
    onGround = false;
    isCollided = false;
    velocityChanged = false;
    field_9293_aM = true;
    isDead = false;
    yOffset = 0.0f;
    width = 0.6f;
    height = 1.8f;
    prevDistanceWalkedModified = 0.0f;
    distanceWalkedModified = 0.0f;
    fallDistance = 0.0f;
    nextStepDistance = 1;
    ySize = 0.0f;
    stepHeight = 0.0f;
    noClip = false;
    entityCollisionReduction = 0.0f;
    ticksExisted = 0;
    fireResistance = 1;
    fire = 0;
    inWater = false;
    heartsLife = 0;
    firstUpdate = true;
    immuneToFire = false;
    addedToChunk = false;
    chunkCoordX = 0;
    chunkCoordY = 0;
    chunkCoordZ = 0;
    serverPosX = 0;
    serverPosY = 0;
    serverPosZ = 0;
    ignoreFrustumCheck = false;
    isAirBorne = false;
    entityRiderPitchDelta = 0.0;
    entityRiderYawDelta = 0.0;
    worldObj = world;
    setPosition(0.0, 0.0, 0.0);
    dataWatcher->addObject(0, static_cast<std::int8_t>(0));
    dataWatcher->addObject(1, static_cast<std::int16_t>(300));
    // Java's ctor calls the (virtual) entityInit() and dispatches to the
    // subclass; C++ cannot virtual-dispatch during base construction, so each
    // concrete subclass must call entityInit() at the start of its own ctor.
}

Entity::~Entity()
{
    delete boundingBox;
    delete rand;
    delete dataWatcher;
}

DataWatcher* Entity::getDataWatcher()
{
    return dataWatcher;
}

bool Entity::equals(const Entity& obj) const
{
    return obj.entityId == entityId;
}

int Entity::hashCode() const
{
    return entityId;
}

void Entity::preparePlayerToSpawn()
{
    if (worldObj == nullptr)
    {
        return;
    }
    // Spawn placement must stay inside a finite map; the columns outside the
    // border are solid, so an out-of-bounds spawn could never find
    // free space and the search below would climb forever.
    if (worldObj->isFiniteWorld())
    {
        const double margin = static_cast<double>(width) / 2.0 + 0.05;
        const double minXZ = static_cast<double>(worldObj->getWorldMinBlock()) + margin;
        const double maxXZ = static_cast<double>(worldObj->getWorldMaxBlock()) - margin;
        if (posX < minXZ) posX = minXZ;
        else if (posX > maxXZ) posX = maxXZ;
        if (posZ < minXZ) posZ = minXZ;
        else if (posZ > maxXZ) posZ = maxXZ;
    }
    int attempts = 0;
    do
    {
        if (posY <= 0.0)
        {
            break;
        }
        setPosition(posX, posY, posZ);
        if (worldObj->getCollidingBoundingBoxes(this, boundingBox).empty())
        {
            break;
        }
        posY += 1.0;
    }
    while (++attempts < 128);
    motionX = motionY = motionZ = 0.0;
    rotationPitch = 0.0f;
}

void Entity::setEntityDead()
{
    isDead = true;
}

void Entity::setSize(float f, float f1)
{
    width = f;
    height = f1;
}

void Entity::setRotation(float f, float f1)
{
    rotationYaw = std::fmod(f, 360.0f);
    rotationPitch = std::fmod(f1, 360.0f);
}

void Entity::setPosition(double d, double d1, double d2)
{
    float f = width / 2.0f;
    // Deliberately no world-bound clamp here. The console border is a wall of
    // invisible blocks resolved by collision only, so brute-force entries
    // (noclip, an ender pearl thrown against the wall) still get the player
    // outside - where they are then wedged inside those solid columns.
    posX = d;
    posY = d1;
    posZ = d2;
    float f1 = height;
    boundingBox->setBounds(d - (double)f, (d1 - (double)yOffset) + (double)ySize, d2 - (double)f, d + (double)f, (d1 - (double)yOffset) + (double)ySize + (double)f1, d2 + (double)f);
}

void Entity::setAngles(float f, float f1)
{
    float f2 = rotationPitch;
    float f3 = rotationYaw;
    rotationYaw += (float)((double)f * 0.15);
    rotationPitch -= (float)((double)f1 * 0.15);
    if (rotationPitch < -90.0f)
    {
        rotationPitch = -90.0f;
    }
    if (rotationPitch > 90.0f)
    {
        rotationPitch = 90.0f;
    }
    prevRotationPitch += rotationPitch - f2;
    prevRotationYaw += rotationYaw - f3;
}

void Entity::onUpdate()
{
    onEntityUpdate();
}

void Entity::onEntityUpdate()
{
    if (ridingEntity != nullptr && ridingEntity->isDead)
    {
        ridingEntity = nullptr;
    }
    ticksExisted++;
    prevDistanceWalkedModified = distanceWalkedModified;
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    prevRotationPitch = rotationPitch;
    prevRotationYaw = rotationYaw;
    if (isSprinting())
    {
        int i = RevisionEngine::util::MathHelper::floor_double(posX);
        int j = RevisionEngine::util::MathHelper::floor_double(posY - 0.20000000298023224 - (double)yOffset);
        int k = RevisionEngine::util::MathHelper::floor_double(posZ);
        int j1 = worldObj->getBlockId(i, j, k);
        if (j1 > 0)
        {
            worldObj->spawnParticle("tilecrack_" + std::to_string(j1), posX + ((double)rand->nextFloat() - 0.5) * (double)width, boundingBox->minY + 0.1, posZ + ((double)rand->nextFloat() - 0.5) * (double)width, -motionX * 4.0, 1.5, -motionZ * 4.0);
        }
    }
    if (handleWaterMovement())
    {
        if (!inWater && !firstUpdate)
        {
            float f = RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX * 0.20000000298023224 + motionY * motionY + motionZ * motionZ * 0.20000000298023224) * 0.2f;
            if (f > 1.0f)
            {
                f = 1.0f;
            }
            worldObj->playSoundAtEntity(this, "random.splash", f, 1.0f + (rand->nextFloat() - rand->nextFloat()) * 0.4f);
            float f1 = (float)RevisionEngine::util::MathHelper::floor_double(boundingBox->minY);
            for (int l = 0; (float)l < 1.0f + width * 20.0f; l++)
            {
                float f2 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                float f4 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                worldObj->spawnParticle("bubble", posX + (double)f2, f1 + 1.0f, posZ + (double)f4, motionX, motionY - (double)(rand->nextFloat() * 0.2f), motionZ);
            }
            for (int i1 = 0; (float)i1 < 1.0f + width * 20.0f; i1++)
            {
                float f3 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                float f5 = (rand->nextFloat() * 2.0f - 1.0f) * width;
                worldObj->spawnParticle("splash", posX + (double)f3, f1 + 1.0f, posZ + (double)f5, motionX, motionY, motionZ);
            }
        }
        fallDistance = 0.0f;
        inWater = true;
        fire = 0;
    }
    else
    {
        inWater = false;
    }
    if (worldObj->multiplayerWorld)
    {
        fire = 0;
    }
    else if (fire > 0)
    {
        if (immuneToFire)
        {
            fire -= 4;
            if (fire < 0)
            {
                fire = 0;
            }
        }
        else
        {
            if (fire % 20 == 0)
            {
                attackEntityFrom(DamageSource::onFire, 1);
            }
            fire--;
        }
    }
    if (handleLavaMovement())
    {
        setOnFireFromLava();
        fallDistance *= 0.5f;
    }
    if (posY < -64.0)
    {
        kill();
    }
    if (!worldObj->multiplayerWorld)
    {
        setFlag(0, fire > 0);
        setFlag(2, ridingEntity != nullptr);
    }
    firstUpdate = false;
}

void Entity::setOnFireFromLava()
{
    if (!immuneToFire)
    {
        attackEntityFrom(DamageSource::lava, 4);
        setFire(15);
    }
}

void Entity::setFire(int i)
{
    int j = i * 20;
    if (fire < j)
    {
        fire = j;
    }
}

void Entity::extinguish()
{
    fire = 0;
}

void Entity::kill()
{
    setEntityDead();
}

bool Entity::isOffsetPositionInLiquid(double d, double d1, double d2)
{
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = boundingBox->getOffsetBoundingBox(d, d1, d2);
    std::vector<RevisionEngine::util::AxisAlignedBB*> list = worldObj->getCollidingBoundingBoxes(this, axisalignedbb);
    if (list.size() > 0)
    {
        return false;
    }
    return !worldObj->getIsAnyLiquid(axisalignedbb);
}

void Entity::moveEntity(double d, double d1, double d2)
{
    if (!std::isfinite(d) || !std::isfinite(d1) || !std::isfinite(d2))
    {
        d = 0.0;
        d1 = 0.0;
        d2 = 0.0;
    }
    // Finite worlds (console/pocket) are sealed by World::getCollidingBoundingBoxes,
    // which reports the columns outside the map as solid rock.
    if (noClip)
    {
        boundingBox->offset(d, d1, d2);
        posX = (boundingBox->minX + boundingBox->maxX) / 2.0;
        posY = (boundingBox->minY + (double)yOffset) - (double)ySize;
        posZ = (boundingBox->minZ + boundingBox->maxZ) / 2.0;
        return;
    }
    if (worldObj != nullptr)
    {
        const double sweepMinX = boundingBox->minX + (d < 0.0 ? d : 0.0);
        const double sweepMaxX = boundingBox->maxX + (d > 0.0 ? d : 0.0);
        const double sweepMinZ = boundingBox->minZ + (d2 < 0.0 ? d2 : 0.0);
        const double sweepMaxZ = boundingBox->maxZ + (d2 > 0.0 ? d2 : 0.0);
        const int minChunkX = RevisionEngine::util::MathHelper::floor_double(sweepMinX) >> 4;
        const int maxChunkX = RevisionEngine::util::MathHelper::floor_double(sweepMaxX) >> 4;
        const int minChunkZ = RevisionEngine::util::MathHelper::floor_double(sweepMinZ) >> 4;
        const int maxChunkZ = RevisionEngine::util::MathHelper::floor_double(sweepMaxZ) >> 4;
        bool chunksReady = true;
        for (int chunkX = minChunkX; chunkX <= maxChunkX && chunksReady; chunkX++)
        {
            for (int chunkZ = minChunkZ; chunkZ <= maxChunkZ && chunksReady; chunkZ++)
            {
                if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(chunkX, chunkZ))
                {
                    continue;
                }
                if (!worldObj->isChunkLoaded(chunkX, chunkZ))
                {
                    chunksReady = false;
                }
            }
        }
        if (!chunksReady)
        {
            motionX = 0.0;
            motionY = 0.0;
            motionZ = 0.0;
            return;
        }
    }
    ySize *= 0.4f;
    double d3 = posX;
    double d4 = posZ;
    if (isInWeb)
    {
        isInWeb = false;
        d *= 0.25;
        d1 *= 0.05000000074505806;
        d2 *= 0.25;
        motionX = 0.0;
        motionY = 0.0;
        motionZ = 0.0;
    }
    double d5 = d;
    double d6 = d1;
    double d7 = d2;
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = boundingBox->copy();
    bool flag = onGround && isSneaking();
    if (flag)
    {
        double d8 = 0.050000000000000003;
        for (; d != 0.0 && worldObj->getCollidingBoundingBoxes(this, boundingBox->getOffsetBoundingBox(d, -1.0, 0.0)).size() == 0; d5 = d)
        {
            if (d < d8 && d >= -d8)
            {
                d = 0.0;
                continue;
            }
            if (d > 0.0)
            {
                d -= d8;
            }
            else
            {
                d += d8;
            }
        }
        for (; d2 != 0.0 && worldObj->getCollidingBoundingBoxes(this, boundingBox->getOffsetBoundingBox(0.0, -1.0, d2)).size() == 0; d7 = d2)
        {
            if (d2 < d8 && d2 >= -d8)
            {
                d2 = 0.0;
                continue;
            }
            if (d2 > 0.0)
            {
                d2 -= d8;
            }
            else
            {
                d2 += d8;
            }
        }
    }
    std::vector<RevisionEngine::util::AxisAlignedBB*> list = worldObj->getCollidingBoundingBoxes(this, boundingBox->addCoord(d, d1, d2));
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        d1 = list[i]->calculateYOffset(*boundingBox, d1);
    }
    boundingBox->offset(0.0, d1, 0.0);
    if (!field_9293_aM && d6 != d1)
    {
        d = d1 = d2 = 0.0;
    }
    bool flag1 = onGround || d6 != d1 && d6 < 0.0;
    for (int j = 0; j < static_cast<int>(list.size()); j++)
    {
        d = list[j]->calculateXOffset(*boundingBox, d);
    }
    boundingBox->offset(d, 0.0, 0.0);
    if (!field_9293_aM && d5 != d)
    {
        d = d1 = d2 = 0.0;
    }
    for (int k = 0; k < static_cast<int>(list.size()); k++)
    {
        d2 = list[k]->calculateZOffset(*boundingBox, d2);
    }
    boundingBox->offset(0.0, 0.0, d2);
    if (!field_9293_aM && d7 != d2)
    {
        d = d1 = d2 = 0.0;
    }
    if (stepHeight > 0.0f && flag1 && (flag || ySize < 0.05f) && (d5 != d || d7 != d2))
    {
        double d9 = d;
        double d11 = d1;
        double d13 = d2;
        d = d5;
        d1 = stepHeight;
        d2 = d7;
        RevisionEngine::util::AxisAlignedBB* axisalignedbb1 = boundingBox->copy();
        boundingBox->setBB(*axisalignedbb);
        std::vector<RevisionEngine::util::AxisAlignedBB*> list1 = worldObj->getCollidingBoundingBoxes(this, boundingBox->addCoord(d, d1, d2));
        for (int j2 = 0; j2 < static_cast<int>(list1.size()); j2++)
        {
            d1 = list1[j2]->calculateYOffset(*boundingBox, d1);
        }
        boundingBox->offset(0.0, d1, 0.0);
        if (!field_9293_aM && d6 != d1)
        {
            d = d1 = d2 = 0.0;
        }
        for (int k2 = 0; k2 < static_cast<int>(list1.size()); k2++)
        {
            d = list1[k2]->calculateXOffset(*boundingBox, d);
        }
        boundingBox->offset(d, 0.0, 0.0);
        if (!field_9293_aM && d5 != d)
        {
            d = d1 = d2 = 0.0;
        }
        for (int l2 = 0; l2 < static_cast<int>(list1.size()); l2++)
        {
            d2 = list1[l2]->calculateZOffset(*boundingBox, d2);
        }
        boundingBox->offset(0.0, 0.0, d2);
        if (!field_9293_aM && d7 != d2)
        {
            d = d1 = d2 = 0.0;
        }
        if (!field_9293_aM && d6 != d1)
        {
            d = d1 = d2 = 0.0;
        }
        else
        {
            d1 = -stepHeight;
            for (int i3 = 0; i3 < static_cast<int>(list1.size()); i3++)
            {
                d1 = list1[i3]->calculateYOffset(*boundingBox, d1);
            }
            boundingBox->offset(0.0, d1, 0.0);
        }
        if (d9 * d9 + d13 * d13 >= d * d + d2 * d2)
        {
            d = d9;
            d1 = d11;
            d2 = d13;
            boundingBox->setBB(*axisalignedbb1);
        }
        else
        {
            double d14 = boundingBox->minY - (double)(int)boundingBox->minY;
            if (d14 > 0.0)
            {
                ySize += (float)(d14 + 0.01);
            }
        }
    }
    // Console worlds - including the invisible border columns outside them -
    // sit on a bedrock floor at y=0 and have no void underneath. Pocket worlds
    // and the End deliberately keep an open void. An entity that is wedged
    // inside a console border shell (or is otherwise pushed under the map)
    // is put back on that floor here instead of falling forever.
    if (worldObj != nullptr && worldObj->hasWorldFloor() && boundingBox->minY < 0.0)
    {
        const double lift = -boundingBox->minY;
        boundingBox->offset(0.0, lift, 0.0);
        d1 += lift;
        if (motionY < 0.0)
        {
            motionY = 0.0;
        }
    }
    posX = (boundingBox->minX + boundingBox->maxX) / 2.0;
    posY = (boundingBox->minY + (double)yOffset) - (double)ySize;
    posZ = (boundingBox->minZ + boundingBox->maxZ) / 2.0;
    isCollidedHorizontally = d5 != d || d7 != d2;
    isCollidedVertically = d6 != d1;
    onGround = d6 != d1 && d6 < 0.0;
    isCollided = isCollidedHorizontally || isCollidedVertically;
    updateFallState(d1, onGround);
    if (d5 != d)
    {
        motionX = 0.0;
    }
    if (d6 != d1)
    {
        motionY = 0.0;
    }
    if (d7 != d2)
    {
        motionZ = 0.0;
    }
    double d10 = posX - d3;
    double d12 = posZ - d4;
    if (canTriggerWalking() && !flag && ridingEntity == nullptr)
    {
        distanceWalkedModified += (float)((double)RevisionEngine::util::MathHelper::sqrt_double(d10 * d10 + d12 * d12) * 0.59999999999999998);
        int l = RevisionEngine::util::MathHelper::floor_double(posX);
        int j1 = RevisionEngine::util::MathHelper::floor_double(posY - 0.20000000298023224 - (double)yOffset);
        int l1 = RevisionEngine::util::MathHelper::floor_double(posZ);
        int j3 = worldObj->getBlockId(l, j1, l1);
        // Beta 1.7.3 (Entity.onEntityUpdate) gives a fence directly underneath
        // the entity priority over the block it stands on, with no condition.
        if (worldObj->getBlockId(l, j1 - 1, l1) == Block::fence->blockID &&
            (j3 == 0 || BetaContent::isBetaWorld(worldObj)))
        {
            j3 = Block::fence->blockID;
        }
        if (distanceWalkedModified > (float)nextStepDistance && j3 > 0)
        {
            nextStepDistance = (int)distanceWalkedModified + 1;
            func_41002_a(l, j1, l1, j3);
            Block::blocksList[j3]->onEntityWalking(worldObj, l, j1, l1, this);
        }
    }
    int i1 = RevisionEngine::util::MathHelper::floor_double(boundingBox->minX + 0.001);
    int k1 = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY + 0.001);
    int i2 = RevisionEngine::util::MathHelper::floor_double(boundingBox->minZ + 0.001);
    int k3 = RevisionEngine::util::MathHelper::floor_double(boundingBox->maxX - 0.001);
    int l3 = RevisionEngine::util::MathHelper::floor_double(boundingBox->maxY - 0.001);
    int i4 = RevisionEngine::util::MathHelper::floor_double(boundingBox->maxZ - 0.001);
    if (worldObj->checkChunksExist(i1, k1, i2, k3, l3, i4))
    {
        for (int j4 = i1; j4 <= k3; j4++)
        {
            for (int k4 = k1; k4 <= l3; k4++)
            {
                for (int l4 = i2; l4 <= i4; l4++)
                {
                    int i5 = worldObj->getBlockId(j4, k4, l4);
                    if (i5 > 0)
                    {
                        Block::blocksList[i5]->onEntityCollidedWithBlock(worldObj, j4, k4, l4, this);
                    }
                }
            }
        }
    }
    bool flag2 = isWet();
    if (worldObj->isBoundingBoxBurning(boundingBox->contract(0.001, 0.001, 0.001)))
    {
        dealFireDamage(1);
        if (!flag2)
        {
            fire++;
            if (fire == 0)
            {
                setFire(8);
            }
        }
    }
    else if (fire <= 0)
    {
        fire = -fireResistance;
    }
    if (flag2 && fire > 0)
    {
        worldObj->playSoundAtEntity(this, "random.fizz", 0.7f, 1.6f + (rand->nextFloat() - rand->nextFloat()) * 0.4f);
        fire = -fireResistance;
    }
}

void Entity::func_41002_a(int i, int j, int k, int l)
{
    StepSound* stepsound = Block::blocksList[l]->stepSound;
    if (worldObj->getBlockId(i, j + 1, k) == Block::snow->blockID)
    {
        stepsound = Block::snow->stepSound;
        worldObj->playSoundAtEntity(this, stepsound->stepSoundDir2(), stepsound->getVolume() * 0.15f, stepsound->getPitch());
    }
    else if (!Block::blocksList[l]->blockMaterial->getIsLiquid())
    {
        worldObj->playSoundAtEntity(this, stepsound->stepSoundDir2(), stepsound->getVolume() * 0.15f, stepsound->getPitch());
    }
}

bool Entity::canTriggerWalking()
{
    return true;
}

void Entity::updateFallState(double d, bool flag)
{
    if (flag)
    {
        if (fallDistance > 0.0f)
        {
            if (dynamic_cast<EntityLiving*>(this) != nullptr)
            {
                int i = RevisionEngine::util::MathHelper::floor_double(posX);
                int j = RevisionEngine::util::MathHelper::floor_double(posY - 0.20000000298023224 - (double)yOffset);
                int k = RevisionEngine::util::MathHelper::floor_double(posZ);
                int l = worldObj->getBlockId(i, j, k);
                if (l == 0 && worldObj->getBlockId(i, j - 1, k) == Block::fence->blockID)
                {
                    l = worldObj->getBlockId(i, j - 1, k);
                }
                if (l > 0)
                {
                    Block::blocksList[l]->func_43001_a(worldObj, i, j, k, this, fallDistance);
                }
            }
            fall(fallDistance);
            fallDistance = 0.0f;
        }
    }
    else if (d < 0.0)
    {
        fallDistance -= (float)d;
    }
}

RevisionEngine::util::AxisAlignedBB* Entity::getBoundingBox()
{
    return nullptr;
}

void Entity::dealFireDamage(int i)
{
    if (!immuneToFire)
    {
        attackEntityFrom(DamageSource::inFire, i);
    }
}

bool Entity::isImmuneToFire()
{
    return immuneToFire;
}

void Entity::fall(float f)
{
    if (riddenByEntity != nullptr)
    {
        riddenByEntity->fall(f);
    }
}

bool Entity::isWet()
{
    return inWater || worldObj->canLightningStrikeAt(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ));
}

bool Entity::isInWater()
{
    return inWater;
}

bool Entity::handleWaterMovement()
{
    return worldObj->handleMaterialAcceleration(boundingBox->expand(0.0, -0.40000000596046448, 0.0)->contract(0.001, 0.001, 0.001), Material::water, this);
}

bool Entity::isInsideOfMaterial(Material* material)
{
    double d = posY + (double)getEyeHeight();
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(d);
    int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    int l = worldObj->getBlockId(i, j, k);
    if (l != 0 && Block::blocksList[l]->blockMaterial == material)
    {
        float f = BlockFluid::getFluidHeightPercent(worldObj->getBlockMetadata(i, j, k)) - 0.1111111f;
        float f1 = (float)(j + 1) - f;
        return d < (double)f1;
    }
    else
    {
        return false;
    }
}

float Entity::getEyeHeight()
{
    return 0.0f;
}

bool Entity::handleLavaMovement()
{
    return worldObj->isMaterialInBB(boundingBox->expand(-0.10000000149011612, -0.40000000596046448, -0.10000000149011612), Material::lava);
}

void Entity::moveFlying(float f, float f1, float f2)
{
    float f3 = RevisionEngine::util::MathHelper::sqrt_float(f * f + f1 * f1);
    if (f3 < 0.01f)
    {
        return;
    }
    if (f3 < 1.0f)
    {
        f3 = 1.0f;
    }
    f3 = f2 / f3;
    f *= f3;
    f1 *= f3;
    float f4 = RevisionEngine::util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f);
    float f5 = RevisionEngine::util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f);
    motionX += f * f5 - f1 * f4;
    motionZ += f1 * f5 + f * f4;
}

int Entity::getEntityBrightnessForRender(float f)
{
    (void)f;
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->blockExists(i, worldObj->worldHeight / 2, j))
    {
        double d = (boundingBox->maxY - boundingBox->minY) * 0.66000000000000003;
        int k = RevisionEngine::util::MathHelper::floor_double((posY - (double)yOffset) + d);
        return worldObj->getLightBrightnessForSkyBlocks(i, k, j, 0);
    }
    else
    {
        return 0;
    }
}

float Entity::getEntityBrightness(float f)
{
    (void)f;
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->blockExists(i, worldObj->worldHeight / 2, j))
    {
        double d = (boundingBox->maxY - boundingBox->minY) * 0.66000000000000003;
        int k = RevisionEngine::util::MathHelper::floor_double((posY - (double)yOffset) + d);
        return worldObj->getLightBrightness(i, k, j);
    }
    else
    {
        return 0.0f;
    }
}

void Entity::setWorld(World* world)
{
    worldObj = world;
}

void Entity::setPositionAndRotation(double d, double d1, double d2, float f, float f1)
{
    prevPosX = posX = d;
    prevPosY = posY = d1;
    prevPosZ = posZ = d2;
    prevRotationYaw = rotationYaw = f;
    prevRotationPitch = rotationPitch = f1;
    ySize = 0.0f;
    double d3 = prevRotationYaw - f;
    if (d3 < -180.0)
    {
        prevRotationYaw += 360.0f;
    }
    if (d3 >= 180.0)
    {
        prevRotationYaw -= 360.0f;
    }
    setPosition(posX, posY, posZ);
    setRotation(f, f1);
}

void Entity::setLocationAndAngles(double d, double d1, double d2, float f, float f1)
{
    lastTickPosX = prevPosX = posX = d;
    lastTickPosY = prevPosY = posY = d1 + (double)yOffset;
    lastTickPosZ = prevPosZ = posZ = d2;
    rotationYaw = f;
    rotationPitch = f1;
    setPosition(posX, posY, posZ);
}

float Entity::getDistanceToEntity(Entity* entity)
{
    float f = (float)(posX - entity->posX);
    float f1 = (float)(posY - entity->posY);
    float f2 = (float)(posZ - entity->posZ);
    return RevisionEngine::util::MathHelper::sqrt_float(f * f + f1 * f1 + f2 * f2);
}

double Entity::getDistanceSq(double d, double d1, double d2)
{
    double d3 = posX - d;
    double d4 = posY - d1;
    double d5 = posZ - d2;
    return d3 * d3 + d4 * d4 + d5 * d5;
}

double Entity::getDistance(double d, double d1, double d2)
{
    double d3 = posX - d;
    double d4 = posY - d1;
    double d5 = posZ - d2;
    return (double)RevisionEngine::util::MathHelper::sqrt_double(d3 * d3 + d4 * d4 + d5 * d5);
}

double Entity::getDistanceSqToEntity(Entity* entity)
{
    double d = posX - entity->posX;
    double d1 = posY - entity->posY;
    double d2 = posZ - entity->posZ;
    return d * d + d1 * d1 + d2 * d2;
}

void Entity::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    (void)entityplayer;
}

void Entity::applyEntityCollision(Entity* entity)
{
    if (entity->riddenByEntity == this || entity->ridingEntity == this)
    {
        return;
    }
    double d = entity->posX - posX;
    double d1 = entity->posZ - posZ;
    double d2 = RevisionEngine::util::MathHelper::abs_max(d, d1);
    if (d2 >= 0.0099999997764825821)
    {
        d2 = RevisionEngine::util::MathHelper::sqrt_double(d2);
        d /= d2;
        d1 /= d2;
        double d3 = 1.0 / d2;
        if (d3 > 1.0)
        {
            d3 = 1.0;
        }
        d *= d3;
        d1 *= d3;
        d *= 0.05000000074505806;
        d1 *= 0.05000000074505806;
        d *= 1.0f - entityCollisionReduction;
        d1 *= 1.0f - entityCollisionReduction;
        addVelocity(-d, 0.0, -d1);
        entity->addVelocity(d, 0.0, d1);
    }
}

void Entity::addVelocity(double d, double d1, double d2)
{
    motionX += d;
    motionY += d1;
    motionZ += d2;
    isAirBorne = true;
}

void Entity::setBeenAttacked()
{
    velocityChanged = true;
}

bool Entity::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)damagesource;
    (void)i;
    setBeenAttacked();
    return false;
}

// Java 1.5.2 Entity.java:2269. Entities that must not be hit with a held
// item (arrows, dropped items, xp orbs, fx) override this to return false.
bool Entity::canAttackWithItem()
{
    return true;
}

// Java 1.5.2 Entity.java:2274.
bool Entity::func_85031_j(Entity* entity)
{
    (void)entity;
    return false;
}

// Java 1.5.2 Entity.java:2287.
bool Entity::isEntityInvulnerable() const
{
    return invulnerable;
}

bool Entity::setEntityInvulnerable(bool flag)
{
    bool flag1 = invulnerable;
    invulnerable = flag;
    return flag1;
}

bool Entity::canBeCollidedWith()
{
    return false;
}

bool Entity::canBePushed()
{
    return false;
}

void Entity::addToPlayerScore(Entity* entity, int i)
{
    (void)entity;
    (void)i;
}

bool Entity::isInRangeToRenderVec3D(RevisionEngine::util::Vec3D* vec3d)
{
    double d = posX - vec3d->xCoord;
    double d1 = posY - vec3d->yCoord;
    double d2 = posZ - vec3d->zCoord;
    double d3 = d * d + d1 * d1 + d2 * d2;
    return isInRangeToRenderDist(d3);
}

bool Entity::isInRangeToRenderDist(double d)
{
    double d1 = boundingBox->getAverageEdgeLength();
    d1 *= 64.0 * renderDistanceWeight;
    return d < d1 * d1;
}

std::string Entity::getTranslatedEntityName()
{
    // Java Entity.getTranslatedEntityName: returns getEntityName(); base
    // entities have no registered name, so fall back to "generic".
    const std::string entityString = getEntityString();
    return entityString.empty() ? "generic" : entityString;
}

std::string Entity::getEntityTexture()
{
    return "";
}

bool Entity::addEntityID(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    std::string s = getEntityString();
    if (isDead || s == "")
    {
        return false;
    }
    else
    {
        nbttagcompound->setString("id", s);
        writeToNBT(nbttagcompound);
        return true;
    }
}

void Entity::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    const double dpos[] = {posX, posY + (double)ySize, posZ};
    nbttagcompound->setTag("Pos", newDoubleNBTList(dpos, 3));
    const double dmotion[] = {motionX, motionY, motionZ};
    nbttagcompound->setTag("Motion", newDoubleNBTList(dmotion, 3));
    const float drotation[] = {rotationYaw, rotationPitch};
    nbttagcompound->setTag("Rotation", newFloatNBTList(drotation, 2));
    nbttagcompound->setFloat("FallDistance", fallDistance);
    nbttagcompound->setShort("Fire", static_cast<std::int16_t>(fire));
    nbttagcompound->setShort("Air", static_cast<std::int16_t>(getAir()));
    nbttagcompound->setBoolean("OnGround", onGround);
    nbttagcompound->setBoolean("Invulnerable", invulnerable);
    writeEntityToNBT(nbttagcompound);
}

void Entity::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Pos");
    RevisionEngine::nbt::NBTTagList* nbttaglist1 = nbttagcompound->getTagList("Motion");
    RevisionEngine::nbt::NBTTagList* nbttaglist2 = nbttagcompound->getTagList("Rotation");
    motionX = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist1->tagAt(0))->doubleValue;
    motionY = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist1->tagAt(1))->doubleValue;
    motionZ = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist1->tagAt(2))->doubleValue;
    if (std::abs(motionX) > 10.0)
    {
        motionX = 0.0;
    }
    if (std::abs(motionY) > 10.0)
    {
        motionY = 0.0;
    }
    if (std::abs(motionZ) > 10.0)
    {
        motionZ = 0.0;
    }
    prevPosX = lastTickPosX = posX = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist->tagAt(0))->doubleValue;
    prevPosY = lastTickPosY = posY = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist->tagAt(1))->doubleValue;
    prevPosZ = lastTickPosZ = posZ = static_cast<RevisionEngine::nbt::NBTTagDouble*>(nbttaglist->tagAt(2))->doubleValue;
    prevRotationYaw = rotationYaw = static_cast<RevisionEngine::nbt::NBTTagFloat*>(nbttaglist2->tagAt(0))->floatValue;
    prevRotationPitch = rotationPitch = static_cast<RevisionEngine::nbt::NBTTagFloat*>(nbttaglist2->tagAt(1))->floatValue;
    fallDistance = nbttagcompound->getFloat("FallDistance");
    fire = nbttagcompound->getShort("Fire");
    setAir(nbttagcompound->getShort("Air"));
    onGround = nbttagcompound->getBoolean("OnGround");
    invulnerable = nbttagcompound->getBoolean("Invulnerable");
    setPosition(posX, posY, posZ);
    setRotation(rotationYaw, rotationPitch);
    readEntityFromNBT(nbttagcompound);
}

const std::string Entity::getEntityString()
{
    return "";
}

RevisionEngine::nbt::NBTTagList* Entity::newDoubleNBTList(const double* ad, int length)
{
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();
    for (int j = 0; j < length; j++)
    {
        nbttaglist->setTag(new RevisionEngine::nbt::NBTTagDouble("", ad[j]));
    }
    return nbttaglist;
}

RevisionEngine::nbt::NBTTagList* Entity::newFloatNBTList(const float* af, int length)
{
    RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();
    for (int j = 0; j < length; j++)
    {
        nbttaglist->setTag(new RevisionEngine::nbt::NBTTagFloat("", af[j]));
    }
    return nbttaglist;
}

float Entity::getShadowSize()
{
    return height / 2.0f;
}

EntityItem* Entity::dropItem(int i, int j)
{
    return dropItemWithOffset(i, j, 0.0f);
}

EntityItem* Entity::dropItemWithOffset(int i, int j, float f)
{
    return entityDropItem(new ItemStack(i, j, 0), f);
}

EntityItem* Entity::entityDropItem(ItemStack* itemstack, float f)
{
    EntityItem* entityitem = new EntityItem(worldObj, posX, posY + (double)f, posZ, itemstack);
    entityitem->delayBeforeCanPickup = 10;
    worldObj->spawnEntityInWorld(entityitem);
    return entityitem;
}

bool Entity::isEntityAlive()
{
    return !isDead;
}

bool Entity::isEntityInsideOpaqueBlock()
{
    for (int i = 0; i < 8; i++)
    {
        float f = ((float)((i >> 0) % 2) - 0.5f) * width * 0.8f;
        float f1 = ((float)((i >> 1) % 2) - 0.5f) * 0.1f;
        float f2 = ((float)((i >> 2) % 2) - 0.5f) * width * 0.8f;
        int j = RevisionEngine::util::MathHelper::floor_double(posX + (double)f);
        int k = RevisionEngine::util::MathHelper::floor_double(posY + (double)getEyeHeight() + (double)f1);
        int l = RevisionEngine::util::MathHelper::floor_double(posZ + (double)f2);
        if (worldObj->isBlockNormalCube(j, k, l))
        {
            return true;
        }
    }
    return false;
}

bool Entity::interact(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return false;
}

RevisionEngine::util::AxisAlignedBB* Entity::getCollisionBox(Entity* entity)
{
    (void)entity;
    return nullptr;
}

void Entity::updateRidden()
{
    if (ridingEntity->isDead)
    {
        ridingEntity = nullptr;
        return;
    }
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    onUpdate();
    if (ridingEntity == nullptr)
    {
        return;
    }
    ridingEntity->updateRiderPosition();
    entityRiderYawDelta += ridingEntity->rotationYaw - ridingEntity->prevRotationYaw;
    entityRiderPitchDelta += ridingEntity->rotationPitch - ridingEntity->prevRotationPitch;
    while (entityRiderYawDelta >= 180.0)
    {
        entityRiderYawDelta -= 360.0;
    }
    while (entityRiderYawDelta < -180.0)
    {
        entityRiderYawDelta += 360.0;
    }
    while (entityRiderPitchDelta >= 180.0)
    {
        entityRiderPitchDelta -= 360.0;
    }
    while (entityRiderPitchDelta < -180.0)
    {
        entityRiderPitchDelta += 360.0;
    }
    double d = entityRiderYawDelta * 0.5;
    double d1 = entityRiderPitchDelta * 0.5;
    float f = 10.0f;
    if (d > (double)f)
    {
        d = f;
    }
    if (d < (double)(-f))
    {
        d = -f;
    }
    if (d1 > (double)f)
    {
        d1 = f;
    }
    if (d1 < (double)(-f))
    {
        d1 = -f;
    }
    entityRiderYawDelta -= d;
    entityRiderPitchDelta -= d1;
    rotationYaw += (float)d;
    rotationPitch += (float)d1;
}

void Entity::updateRiderPosition()
{
    riddenByEntity->setPosition(posX, posY + getMountedYOffset() + riddenByEntity->getYOffset(), posZ);
}

double Entity::getYOffset()
{
    return (double)yOffset;
}

double Entity::getMountedYOffset()
{
    return (double)height * 0.75;
}

void Entity::mountEntity(Entity* entity)
{
    entityRiderPitchDelta = 0.0;
    entityRiderYawDelta = 0.0;
    if (entity == nullptr)
    {
        if (ridingEntity != nullptr)
        {
            setLocationAndAngles(ridingEntity->posX, ridingEntity->boundingBox->minY + (double)ridingEntity->height, ridingEntity->posZ, rotationYaw, rotationPitch);
            ridingEntity->riddenByEntity = nullptr;
        }
        ridingEntity = nullptr;
        return;
    }
    if (ridingEntity == entity)
    {
        ridingEntity->riddenByEntity = nullptr;
        ridingEntity = nullptr;
        setLocationAndAngles(entity->posX, entity->boundingBox->minY + (double)entity->height, entity->posZ, rotationYaw, rotationPitch);
        return;
    }
    if (ridingEntity != nullptr)
    {
        ridingEntity->riddenByEntity = nullptr;
    }
    if (entity->riddenByEntity != nullptr)
    {
        entity->riddenByEntity->ridingEntity = nullptr;
    }
    ridingEntity = entity;
    entity->riddenByEntity = this;
}

void Entity::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    (void)i;
    setPosition(d, d1, d2);
    setRotation(f, f1);
    std::vector<RevisionEngine::util::AxisAlignedBB*> list = worldObj->getCollidingBoundingBoxes(this, boundingBox->contract(0.03125, 0.0, 0.03125));
    if (list.size() > 0)
    {
        double d3 = 0.0;
        for (int j = 0; j < static_cast<int>(list.size()); j++)
        {
            RevisionEngine::util::AxisAlignedBB* axisalignedbb = list[j];
            if (axisalignedbb->maxY > d3)
            {
                d3 = axisalignedbb->maxY;
            }
        }
        d1 += d3 - boundingBox->minY;
        setPosition(d, d1, d2);
    }
}

float Entity::getCollisionBorderSize()
{
    return 0.1f;
}

RevisionEngine::util::Vec3D* Entity::getLookVec()
{
    return nullptr;
}

void Entity::setInPortal()
{
}

void Entity::setVelocity(double d, double d1, double d2)
{
    motionX = d;
    motionY = d1;
    motionZ = d2;
}

void Entity::handleHealthUpdate(std::int8_t byte0)
{
    (void)byte0;
}

void Entity::performHurtAnimation()
{
}

void Entity::updateCloak()
{
}

void Entity::outfitWithItem(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
}

bool Entity::isBurning()
{
    return fire > 0 || getFlag(0);
}

bool Entity::isRiding()
{
    return ridingEntity != nullptr || getFlag(2);
}

bool Entity::isSneaking()
{
    return getFlag(1);
}

bool Entity::isSprinting()
{
    return getFlag(3);
}

void Entity::setSprinting(bool flag)
{
    setFlag(3, flag);
}

bool Entity::isEating()
{
    return getFlag(4);
}

void Entity::setEating(bool flag)
{
    setFlag(4, flag);
}

bool Entity::getFlag(int i)
{
    return (dataWatcher->getWatchableObjectByte(0) & 1 << i) != 0;
}

void Entity::setFlag(int i, bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(0);
    if (flag)
    {
        dataWatcher->updateObject(0, static_cast<std::int8_t>(byte0 | 1 << i));
    }
    else
    {
        dataWatcher->updateObject(0, static_cast<std::int8_t>(byte0 & ~(1 << i)));
    }
}

int Entity::getAir()
{
    return dataWatcher->getWatchableObjectShort(1);
}

void Entity::setAir(int i)
{
    dataWatcher->updateObject(1, static_cast<std::int16_t>(i));
}

void Entity::onStruckByLightning(EntityLightningBolt* entitylightningbolt)
{
    (void)entitylightningbolt;
    dealFireDamage(5);
    fire++;
    if (fire == 0)
    {
        setFire(8);
    }
}

void Entity::onKillEntity(EntityLiving* entityliving)
{
    (void)entityliving;
}

bool Entity::pushOutOfBlocks(double d, double d1, double d2)
{
    int i = RevisionEngine::util::MathHelper::floor_double(d);
    int j = RevisionEngine::util::MathHelper::floor_double(d1);
    int k = RevisionEngine::util::MathHelper::floor_double(d2);
    double d3 = d - (double)i;
    double d4 = d1 - (double)j;
    double d5 = d2 - (double)k;
    if (worldObj->isBlockNormalCube(i, j, k))
    {
        bool flag = !worldObj->isBlockNormalCube(i - 1, j, k);
        bool flag1 = !worldObj->isBlockNormalCube(i + 1, j, k);
        bool flag2 = !worldObj->isBlockNormalCube(i, j - 1, k);
        bool flag3 = !worldObj->isBlockNormalCube(i, j + 1, k);
        bool flag4 = !worldObj->isBlockNormalCube(i, j, k - 1);
        bool flag5 = !worldObj->isBlockNormalCube(i, j, k + 1);
        std::int8_t byte0 = -1;
        double d6 = 9999.0;
        if (flag && d3 < d6)
        {
            d6 = d3;
            byte0 = 0;
        }
        if (flag1 && 1.0 - d3 < d6)
        {
            d6 = 1.0 - d3;
            byte0 = 1;
        }
        if (flag2 && d4 < d6)
        {
            d6 = d4;
            byte0 = 2;
        }
        if (flag3 && 1.0 - d4 < d6)
        {
            d6 = 1.0 - d4;
            byte0 = 3;
        }
        if (flag4 && d5 < d6)
        {
            d6 = d5;
            byte0 = 4;
        }
        if (flag5 && 1.0 - d5 < d6)
        {
            byte0 = 5;
        }
        float f = rand->nextFloat() * 0.2f + 0.1f;
        if (byte0 == 0)
        {
            motionX = -f;
        }
        if (byte0 == 1)
        {
            motionX = f;
        }
        if (byte0 == 2)
        {
            motionY = -f;
        }
        if (byte0 == 3)
        {
            motionY = f;
        }
        if (byte0 == 4)
        {
            motionZ = -f;
        }
        if (byte0 == 5)
        {
            motionZ = f;
        }
        return true;
    }
    else
    {
        return false;
    }
}

void Entity::setInWeb()
{
    isInWeb = true;
    fallDistance = 0.0f;
}

Entity** Entity::getParts()
{
    return nullptr;
}

bool Entity::isEntityEqual(Entity* entity)
{
    return this == entity;
}

} // namespace RevisionEngine
