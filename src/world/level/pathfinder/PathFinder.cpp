#include "world/level/pathfinder/PathFinder.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockDoor.h"
#include "world/entity/Entity.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/pathfinder/Path.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/pathfinder/PathPoint.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

PathFinder::PathFinder(IBlockAccess* iblockaccess) : worldMap(iblockaccess), path(new Path()), pointMap(), pathOptions{}
{
}

PathFinder::~PathFinder()
{
    delete path;
    for (int key : pointMap.getKeySet())
    {
        delete pointMap.lookup(key);
    }
}

PathEntity* PathFinder::createEntityPathTo(Entity* entity, Entity* entity1, float f)
{
    return createEntityPathTo(entity, entity1->posX, entity1->boundingBox->minY, entity1->posZ, f);
}

PathEntity* PathFinder::createEntityPathTo(Entity* entity, int i, int j, int k, float f)
{
    return createEntityPathTo(entity, static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, f);
}

PathEntity* PathFinder::createEntityPathTo(Entity* entity, double d, double d1, double d2, float f)
{
    path->clearPath();
    pointMap.clearMap();
    PathPoint* pathpoint = openPoint(RevisionEngine::util::MathHelper::floor_double(entity->boundingBox->minX), RevisionEngine::util::MathHelper::floor_double(entity->boundingBox->minY), RevisionEngine::util::MathHelper::floor_double(entity->boundingBox->minZ));
    PathPoint* pathpoint1 = openPoint(RevisionEngine::util::MathHelper::floor_double(d - static_cast<double>(entity->width / 2.0f)), RevisionEngine::util::MathHelper::floor_double(d1), RevisionEngine::util::MathHelper::floor_double(d2 - static_cast<double>(entity->width / 2.0f)));
    PathPoint* pathpoint2 = new PathPoint(RevisionEngine::util::MathHelper::floor_float(entity->width + 1.0f), RevisionEngine::util::MathHelper::floor_float(entity->height + 1.0f), RevisionEngine::util::MathHelper::floor_float(entity->width + 1.0f));
    PathEntity* pathentity = addToPath(entity, pathpoint, pathpoint1, pathpoint2, f);
    delete pathpoint2;
    return pathentity;
}

PathEntity* PathFinder::addToPath(Entity* entity, PathPoint* pathpoint, PathPoint* pathpoint1, PathPoint* pathpoint2, float f)
{
    pathpoint->totalPathDistance = 0.0f;
    pathpoint->distanceToNext = pathpoint->distanceTo(*pathpoint1);
    pathpoint->distanceToTarget = pathpoint->distanceToNext;
    path->clearPath();
    path->addPoint(pathpoint);
    PathPoint* pathpoint3 = pathpoint;
    while (!path->isPathEmpty())
    {
        PathPoint* pathpoint4 = path->dequeue();
        if (pathpoint4->equals(*pathpoint1))
        {
            return createEntityPath(pathpoint, pathpoint1);
        }
        if (pathpoint4->distanceTo(*pathpoint1) < pathpoint3->distanceTo(*pathpoint1))
        {
            pathpoint3 = pathpoint4;
        }
        pathpoint4->isFirst = true;
        int i = findPathOptions(entity, pathpoint4, pathpoint2, pathpoint1, f);
        int j = 0;
        while (j < i)
        {
            PathPoint* pathpoint5 = pathOptions[j];
            float f1 = pathpoint4->totalPathDistance + pathpoint4->distanceTo(*pathpoint5);
            if (!pathpoint5->isAssigned() || f1 < pathpoint5->totalPathDistance)
            {
                pathpoint5->previous = pathpoint4;
                pathpoint5->totalPathDistance = f1;
                pathpoint5->distanceToNext = pathpoint5->distanceTo(*pathpoint1);
                if (pathpoint5->isAssigned())
                {
                    path->changeDistance(pathpoint5, pathpoint5->totalPathDistance + pathpoint5->distanceToNext);
                }
                else
                {
                    pathpoint5->distanceToTarget = pathpoint5->totalPathDistance + pathpoint5->distanceToNext;
                    path->addPoint(pathpoint5);
                }
            }
            j++;
        }
    }
    if (pathpoint3 == pathpoint)
    {
        return nullptr;
    }
    else
    {
        return createEntityPath(pathpoint, pathpoint3);
    }
}

int PathFinder::findPathOptions(Entity* entity, PathPoint* pathpoint, PathPoint* pathpoint1, PathPoint* pathpoint2, float f)
{
    int i = 0;
    int j = 0;
    if (getVerticalOffset(entity, pathpoint->xCoord, pathpoint->yCoord + 1, pathpoint->zCoord, pathpoint1) == 1)
    {
        j = 1;
    }
    PathPoint* pathpoint3 = getSafePoint(entity, pathpoint->xCoord, pathpoint->yCoord, pathpoint->zCoord + 1, pathpoint1, j);
    PathPoint* pathpoint4 = getSafePoint(entity, pathpoint->xCoord - 1, pathpoint->yCoord, pathpoint->zCoord, pathpoint1, j);
    PathPoint* pathpoint5 = getSafePoint(entity, pathpoint->xCoord + 1, pathpoint->yCoord, pathpoint->zCoord, pathpoint1, j);
    PathPoint* pathpoint6 = getSafePoint(entity, pathpoint->xCoord, pathpoint->yCoord, pathpoint->zCoord - 1, pathpoint1, j);
    if (pathpoint3 != nullptr && !pathpoint3->isFirst && pathpoint3->distanceTo(*pathpoint2) < f)
    {
        pathOptions[i++] = pathpoint3;
    }
    if (pathpoint4 != nullptr && !pathpoint4->isFirst && pathpoint4->distanceTo(*pathpoint2) < f)
    {
        pathOptions[i++] = pathpoint4;
    }
    if (pathpoint5 != nullptr && !pathpoint5->isFirst && pathpoint5->distanceTo(*pathpoint2) < f)
    {
        pathOptions[i++] = pathpoint5;
    }
    if (pathpoint6 != nullptr && !pathpoint6->isFirst && pathpoint6->distanceTo(*pathpoint2) < f)
    {
        pathOptions[i++] = pathpoint6;
    }
    return i;
}

PathPoint* PathFinder::getSafePoint(Entity* entity, int i, int j, int k, PathPoint* pathpoint, int l)
{
    PathPoint* pathpoint1 = nullptr;
    if (getVerticalOffset(entity, i, j, k, pathpoint) == 1)
    {
        pathpoint1 = openPoint(i, j, k);
    }
    if (pathpoint1 == nullptr && l > 0 && getVerticalOffset(entity, i, j + l, k, pathpoint) == 1)
    {
        pathpoint1 = openPoint(i, j + l, k);
        j += l;
    }
    if (pathpoint1 != nullptr)
    {
        int i1 = 0;
        int j1 = 0;
        do
        {
            if (j <= 0 || (j1 = getVerticalOffset(entity, i, j - 1, k, pathpoint)) != 1)
            {
                break;
            }
            if (++i1 >= 4)
            {
                return nullptr;
            }
            if (--j > 0)
            {
                pathpoint1 = openPoint(i, j, k);
            }
        }
        while (true);
        if (j1 == -2)
        {
            return nullptr;
        }
    }
    return pathpoint1;
}

PathPoint* PathFinder::openPoint(int i, int j, int k)
{
    int l = PathPoint::func_22329_a(i, j, k);
    PathPoint* pathpoint = pointMap.lookup(l);
    if (pathpoint == nullptr)
    {
        pathpoint = new PathPoint(i, j, k);
        pointMap.addKey(l, pathpoint);
    }
    return pathpoint;
}

int PathFinder::getVerticalOffset(Entity* entity, int i, int j, int k, PathPoint* pathpoint)
{
    (void)entity;
    for (int l = i; l < i + pathpoint->xCoord; l++)
    {
        for (int i1 = j; i1 < j + pathpoint->yCoord; i1++)
        {
            for (int j1 = k; j1 < k + pathpoint->zCoord; j1++)
            {
                int k1 = worldMap->getBlockId(l, i1, j1);
                if (k1 <= 0)
                {
                    continue;
                }
                if (k1 == Block::doorSteel->blockID || k1 == Block::doorWood->blockID)
                {
                    int l1 = worldMap->getBlockMetadata(l, i1, j1);
                    if (!BlockDoor::isOpen(l1))
                    {
                        return 0;
                    }
                    continue;
                }
                Material* material = Block::blocksList[k1]->blockMaterial;
                if (material->getIsSolid())
                {
                    return 0;
                }
                if (material == Material::water)
                {
                    return -1;
                }
                if (material == Material::lava)
                {
                    return -2;
                }
            }
        }
    }
    return 1;
}

PathEntity* PathFinder::createEntityPath(PathPoint* pathpoint, PathPoint* pathpoint1)
{
    (void)pathpoint;
    int i = 1;
    for (PathPoint* pathpoint2 = pathpoint1; pathpoint2->previous != nullptr; pathpoint2 = pathpoint2->previous)
    {
        i++;
    }
    int length = i;
    PathPoint** apathpoint = new PathPoint*[length]();
    PathPoint* pathpoint3 = pathpoint1;
    for (apathpoint[--i] = pathpoint3; pathpoint3->previous != nullptr; apathpoint[--i] = pathpoint3)
    {
        pathpoint3 = pathpoint3->previous;
    }
    return new PathEntity(apathpoint, length);
}

} // namespace RevisionEngine
