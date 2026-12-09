#include "util/MovingObjectPosition.h"

#include "world/phys/Vec3D.h"

namespace RevisionEngine::util
{

MovingObjectPosition::MovingObjectPosition(int x, int y, int z, int side, Vec3D* hit) : typeOfHit(MovingObjectType::Tile), blockX(x), blockY(y), blockZ(z), sideHit(side), hitVec(Vec3D::createVector(hit->xCoord, hit->yCoord, hit->zCoord)), entityHit(nullptr)
{
}

} // namespace RevisionEngine::util
