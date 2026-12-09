#pragma once

#include "util/collections/IntHashMap.h"

namespace RevisionEngine
{

class Entity;
class IBlockAccess;
class Path;
class PathEntity;
class PathPoint;

// A* search over blocks that builds a path between two positions.
class PathFinder
{
public:
    explicit PathFinder(IBlockAccess* iblockaccess);
    ~PathFinder();

    PathEntity* createEntityPathTo(Entity* entity, Entity* entity1, float f);
    PathEntity* createEntityPathTo(Entity* entity, int i, int j, int k, float f);

private:
    PathEntity* createEntityPathTo(Entity* entity, double d, double d1, double d2, float f);
    PathEntity* addToPath(Entity* entity, PathPoint* pathpoint, PathPoint* pathpoint1, PathPoint* pathpoint2, float f);
    int findPathOptions(Entity* entity, PathPoint* pathpoint, PathPoint* pathpoint1, PathPoint* pathpoint2, float f);
    PathPoint* getSafePoint(Entity* entity, int i, int j, int k, PathPoint* pathpoint, int l);
    PathPoint* openPoint(int i, int j, int k);
    int getVerticalOffset(Entity* entity, int i, int j, int k, PathPoint* pathpoint);
    PathEntity* createEntityPath(PathPoint* pathpoint, PathPoint* pathpoint1);

    IBlockAccess* worldMap;
    Path* path;
    IntHashMap<PathPoint*> pointMap;
    PathPoint* pathOptions[32];
};

} // namespace RevisionEngine

