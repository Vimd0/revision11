#include "pathfinding/PathEntity.h"

#include "entity/Entity.h"
#include "pathfinding/PathPoint.h"
#include "util/Vec3D.h"

namespace RevisionEngine
{

PathEntity::PathEntity(PathPoint** apathpoint, int length) : pathLength(length), points(apathpoint), pathIndex(0)
{
}

void PathEntity::incrementPathIndex()
{
    pathIndex++;
}

bool PathEntity::isFinished() const
{
    return pathIndex >= pathLength;
}

PathPoint* PathEntity::getFinalPathPoint() const
{
    return pathLength > 0 ? points[pathLength - 1] : nullptr;
}

RevisionEngine::util::Vec3D* PathEntity::getPosition(Entity* entity)
{
    double d = static_cast<double>(points[pathIndex]->xCoord) + static_cast<double>(static_cast<int>(entity->width + 1.0f)) * 0.5;
    double d1 = points[pathIndex]->yCoord;
    double d2 = static_cast<double>(points[pathIndex]->zCoord) + static_cast<double>(static_cast<int>(entity->width + 1.0f)) * 0.5;
    return RevisionEngine::util::Vec3D::createVector(d, d1, d2);
}

} // namespace RevisionEngine
