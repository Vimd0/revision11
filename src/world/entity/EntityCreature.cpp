#include "world/entity/EntityCreature.h"

#include "world/entity/Entity.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Profiler.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

using RevisionEngine::util::Profiler;

EntityCreature::EntityCreature(World* world) : EntityLiving(world)
{
    hasAttacked = false;
    fleeingTick = 0;
    entityToAttack = nullptr;
    pathToEntity = nullptr;
}

bool EntityCreature::isMovementCeased()
{
    return false;
}

void EntityCreature::updateEntityActionState()
{
    Profiler::startSection("ai");
    if (fleeingTick > 0)
    {
        fleeingTick--;
    }
    hasAttacked = isMovementCeased();
    float f = 16.0f;
    if (entityToAttack == nullptr)
    {
        entityToAttack = findPlayerToAttack();
        if (entityToAttack != nullptr)
        {
            pathToEntity = worldObj->getPathToEntity(this, entityToAttack, f);
        }
    }
    else if (!entityToAttack->isEntityAlive())
    {
        entityToAttack = nullptr;
    }
    else
    {
        float f1 = entityToAttack->getDistanceToEntity(this);
        if (canEntityBeSeen(entityToAttack))
        {
            attackEntity(entityToAttack, f1);
        }
        else
        {
            attackBlockedEntity(entityToAttack, f1);
        }
    }
    Profiler::endSection();
    if (!hasAttacked && entityToAttack != nullptr && (pathToEntity == nullptr || rand->nextInt(20) == 0))
    {
        pathToEntity = worldObj->getPathToEntity(this, entityToAttack, f);
    }
    else if (!hasAttacked && ((pathToEntity == nullptr && rand->nextInt(180) == 0) || rand->nextInt(120) == 0 || fleeingTick > 0) && entityAge < 100)
    {
        updateWanderPath();
    }
    int i = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY + 0.5);
    bool flag = isInWater();
    bool flag1 = handleLavaMovement();
    rotationPitch = 0.0f;
    if (pathToEntity == nullptr || rand->nextInt(100) == 0)
    {
        EntityLiving::updateEntityActionState();
        pathToEntity = nullptr;
        return;
    }
    Profiler::startSection("followpath");
    RevisionEngine::util::Vec3D* vec3d = pathToEntity->getPosition(this);
    for (double d = width * 2.0f; vec3d != nullptr && vec3d->squareDistanceTo(posX, vec3d->yCoord, posZ) < d * d;)
    {
        pathToEntity->incrementPathIndex();
        if (pathToEntity->isFinished())
        {
            vec3d = nullptr;
            pathToEntity = nullptr;
        }
        else
        {
            vec3d = pathToEntity->getPosition(this);
        }
    }
    isJumping = false;
    if (vec3d != nullptr)
    {
        double d1 = vec3d->xCoord - posX;
        double d2 = vec3d->zCoord - posZ;
        double d3 = vec3d->yCoord - static_cast<double>(i);
        float f2 = static_cast<float>((RevisionEngine::util::MathHelper::atan2(d2, d1) * 180.0) / 3.1415927410125732) - 90.0f;
        float f3 = f2 - rotationYaw;
        moveForward = moveSpeed;
        for (; f3 < -180.0f; f3 += 360.0f)
        {
        }
        for (; f3 >= 180.0f; f3 -= 360.0f)
        {
        }
        if (f3 > 30.0f)
        {
            f3 = 30.0f;
        }
        if (f3 < -30.0f)
        {
            f3 = -30.0f;
        }
        rotationYaw += f3;
        if (hasAttacked && entityToAttack != nullptr)
        {
            double d4 = entityToAttack->posX - posX;
            double d5 = entityToAttack->posZ - posZ;
            float f5 = rotationYaw;
            rotationYaw = static_cast<float>((RevisionEngine::util::MathHelper::atan2(d5, d4) * 180.0) / 3.1415927410125732) - 90.0f;
            float f4 = (((f5 - rotationYaw) + 90.0f) * 3.141593f) / 180.0f;
            moveStrafing = -RevisionEngine::util::MathHelper::sin(f4) * moveForward * 1.0f;
            moveForward = RevisionEngine::util::MathHelper::cos(f4) * moveForward * 1.0f;
        }
        if (d3 > 0.0)
        {
            isJumping = true;
        }
    }
    if (entityToAttack != nullptr)
    {
        faceEntity(entityToAttack, 30.0f, 30.0f);
    }
    if (isCollidedHorizontally && !hasPath())
    {
        isJumping = true;
    }
    if (rand->nextFloat() < 0.8f && (flag || flag1))
    {
        isJumping = true;
    }
    Profiler::endSection();
}

void EntityCreature::updateWanderPath()
{
    Profiler::startSection("stroll");
    bool flag = false;
    int i = -1;
    int j = -1;
    int k = -1;
    float f = -99999.0f;
    for (int l = 0; l < 10; l++)
    {
        int i1 = RevisionEngine::util::MathHelper::floor_double((posX + static_cast<double>(rand->nextInt(13))) - 6.0);
        int j1 = RevisionEngine::util::MathHelper::floor_double((posY + static_cast<double>(rand->nextInt(7))) - 3.0);
        int k1 = RevisionEngine::util::MathHelper::floor_double((posZ + static_cast<double>(rand->nextInt(13))) - 6.0);
        float f1 = getBlockPathWeight(i1, j1, k1);
        if (f1 > f)
        {
            f = f1;
            i = i1;
            j = j1;
            k = k1;
            flag = true;
        }
    }
    if (flag)
    {
        pathToEntity = worldObj->getEntityPathToXYZ(this, i, j, k, 10.0f);
    }
    Profiler::endSection();
}

void EntityCreature::attackEntity(Entity* entity, float f)
{
    (void)entity;
    (void)f;
}

void EntityCreature::attackBlockedEntity(Entity* entity, float f)
{
    (void)entity;
    (void)f;
}

float EntityCreature::getBlockPathWeight(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    return 0.0f;
}

Entity* EntityCreature::findPlayerToAttack()
{
    return nullptr;
}

bool EntityCreature::getCanSpawnHere()
{
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY);
    int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    return EntityLiving::getCanSpawnHere() && getBlockPathWeight(i, j, k) >= 0.0f;
}

bool EntityCreature::hasPath()
{
    return pathToEntity != nullptr;
}

void EntityCreature::setPathToEntity(PathEntity* pathentity)
{
    pathToEntity = pathentity;
}

Entity* EntityCreature::getEntityToAttack()
{
    return entityToAttack;
}

void EntityCreature::setEntityToAttack(Entity* entity)
{
    entityToAttack = entity;
}

float EntityCreature::getSpeedModifier()
{
    float f = EntityLiving::getSpeedModifier();
    if (fleeingTick > 0)
    {
        f *= 2.0f;
    }
    return f;
}

} // namespace RevisionEngine
