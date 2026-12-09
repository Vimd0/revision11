#pragma once

namespace RevisionEngine
{
class Entity;
}

namespace RevisionEngine::util
{

class Vec3D;

enum class MovingObjectType
{
    Tile,
    Entity
};

// Result of a ray trace: the block or entity that was hit.
class MovingObjectPosition
{
public:
    MovingObjectType typeOfHit;
    int blockX;
    int blockY;
    int blockZ;
    int sideHit;
    Vec3D* hitVec;
    RevisionEngine::Entity* entityHit;

    MovingObjectPosition(int x, int y, int z, int side, Vec3D* hit);
    MovingObjectPosition(RevisionEngine::Entity* entity) : typeOfHit(MovingObjectType::Entity), blockX(0), blockY(0), blockZ(0), sideHit(-1), hitVec(nullptr), entityHit(entity)
    {
    }
};

} // namespace RevisionEngine::util
