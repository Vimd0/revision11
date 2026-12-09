#pragma once

#include <cstdint>
#include <string>

#include "util/MathHelper.h"

namespace RevisionEngine
{

// One node in a path search, with its cost and predecessor.
class PathPoint
{
public:
    const int xCoord;
    const int yCoord;
    const int zCoord;
    const int hash;
    int index;
    float totalPathDistance;
    float distanceToNext;
    float distanceToTarget;
    PathPoint* previous;
    bool isFirst;

    PathPoint(int i, int j, int k) : xCoord(i), yCoord(j), zCoord(k), hash(func_22329_a(i, j, k)), index(-1), totalPathDistance(0.0f), distanceToNext(0.0f), distanceToTarget(0.0f), previous(0), isFirst(false)
    {
    }

    static int func_22329_a(int i, int j, int k)
    {
        std::uint32_t u = (static_cast<std::uint32_t>(j) & 0xffU) | ((static_cast<std::uint32_t>(i) & 0x7fffU) << 8) | ((static_cast<std::uint32_t>(k) & 0x7fffU) << 24) | (i >= 0 ? 0U : 0x80000000U) | (k >= 0 ? 0U : 0x8000U);
        return static_cast<int>(u);
    }

    float distanceTo(const PathPoint& pathpoint) const
    {
        float f = static_cast<float>(pathpoint.xCoord - xCoord);
        float f1 = static_cast<float>(pathpoint.yCoord - yCoord);
        float f2 = static_cast<float>(pathpoint.zCoord - zCoord);
        return RevisionEngine::util::MathHelper::sqrt_float(f * f + f1 * f1 + f2 * f2);
    }

    bool equals(const PathPoint& pathpoint) const
    {
        return hash == pathpoint.hash && xCoord == pathpoint.xCoord && yCoord == pathpoint.yCoord && zCoord == pathpoint.zCoord;
    }

    int hashCode() const
    {
        return hash;
    }

    bool isAssigned() const
    {
        return index >= 0;
    }

    std::string toString() const
    {
        return std::to_string(xCoord) + ", " + std::to_string(yCoord) + ", " + std::to_string(zCoord);
    }
};

} // namespace RevisionEngine
