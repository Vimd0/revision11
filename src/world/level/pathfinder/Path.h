#pragma once

#include <cstring>
#include <limits>
#include <stdexcept>

#include "world/level/pathfinder/PathPoint.h"

namespace RevisionEngine
{

// Binary heap of open path points ordered by distance to target.
class Path
{
public:
    PathPoint** pathPoints;
    int count;

    Path() : pathPoints(new PathPoint*[1024]()), count(0), length(1024)
    {
    }

    ~Path()
    {
        delete[] pathPoints;
    }

    PathPoint* addPoint(PathPoint* pathpoint)
    {
        if (pathpoint->index >= 0)
        {
            throw std::runtime_error("OW KNOWS!");
        }
        if (count == length)
        {
            PathPoint** apathpoint = new PathPoint*[count << 1]();
            std::memcpy(apathpoint, pathPoints, static_cast<std::size_t>(count) * sizeof(PathPoint*));
            delete[] pathPoints;
            pathPoints = apathpoint;
            length = count << 1;
        }
        pathPoints[count] = pathpoint;
        pathpoint->index = count;
        sortBack(count++);
        return pathpoint;
    }

    void clearPath()
    {
        count = 0;
    }

    PathPoint* dequeue()
    {
        PathPoint* pathpoint = pathPoints[0];
        pathPoints[0] = pathPoints[--count];
        pathPoints[count] = 0;
        if (count > 0)
        {
            sortForward(0);
        }
        pathpoint->index = -1;
        return pathpoint;
    }

    void changeDistance(PathPoint* pathpoint, float f)
    {
        float f1 = pathpoint->distanceToTarget;
        pathpoint->distanceToTarget = f;
        if (f < f1)
        {
            sortBack(pathpoint->index);
        }
        else
        {
            sortForward(pathpoint->index);
        }
    }

    bool isPathEmpty() const
    {
        return count == 0;
    }

private:
    void sortBack(int i)
    {
        PathPoint* pathpoint = pathPoints[i];
        float f = pathpoint->distanceToTarget;
        while (true)
        {
            if (i <= 0)
            {
                break;
            }
            int j = (i - 1) >> 1;
            PathPoint* pathpoint1 = pathPoints[j];
            if (f >= pathpoint1->distanceToTarget)
            {
                break;
            }
            pathPoints[i] = pathpoint1;
            pathpoint1->index = i;
            i = j;
        }
        pathPoints[i] = pathpoint;
        pathpoint->index = i;
    }

    void sortForward(int i)
    {
        PathPoint* pathpoint = pathPoints[i];
        float f = pathpoint->distanceToTarget;
        while (true)
        {
            int j = 1 + (i << 1);
            int k = j + 1;
            if (j >= count)
            {
                break;
            }
            PathPoint* pathpoint1 = pathPoints[j];
            float f1 = pathpoint1->distanceToTarget;
            PathPoint* pathpoint2 = 0;
            float f2 = 0.0f;
            if (k >= count)
            {
                f2 = std::numeric_limits<float>::infinity();
            }
            else
            {
                pathpoint2 = pathPoints[k];
                f2 = pathpoint2->distanceToTarget;
            }
            if (f1 < f2)
            {
                if (f1 >= f)
                {
                    break;
                }
                pathPoints[i] = pathpoint1;
                pathpoint1->index = i;
                i = j;
                continue;
            }
            if (f2 >= f)
            {
                break;
            }
            pathPoints[i] = pathpoint2;
            pathpoint2->index = i;
            i = k;
        }
        pathPoints[i] = pathpoint;
        pathpoint->index = i;
    }

    int length;
};

} // namespace RevisionEngine
