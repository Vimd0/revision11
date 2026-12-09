#pragma once

#include "world/entity/Entity.h"
#include "world/phys/EnumMovingObjectType.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

// Result of a ray trace: a block or entity and the hit point.
class MovingObjectPosition
{
public:
    EnumMovingObjectType typeOfHit;
    int blockX;
    int blockY;
    int blockZ;
    int sideHit;
    RevisionEngine::util::Vec3D* hitVec;
    Entity* entityHit;

    MovingObjectPosition(int i, int j, int k, int l, RevisionEngine::util::Vec3D* vec3d) : typeOfHit(EnumMovingObjectType::TILE), blockX(i), blockY(j), blockZ(k), sideHit(l), hitVec(RevisionEngine::util::Vec3D::createVector(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord)), entityHit(nullptr)
    {
    }

    explicit MovingObjectPosition(Entity* entity): typeOfHit(EnumMovingObjectType::ENTITY), blockX(0), blockY(0), blockZ(0), sideHit(0), hitVec(RevisionEngine::util::Vec3D::createVector(entity->posX, entity->posY, entity->posZ)), entityHit(entity)
    {
    }
};

} // namespace RevisionEngine
