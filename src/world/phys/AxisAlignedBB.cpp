#include "world/phys/AxisAlignedBB.h"

#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

#include <cstddef>
#include <memory>
#include <vector>

namespace RevisionEngine::util
{

namespace
{

std::vector<std::unique_ptr<AxisAlignedBB>> boundingBoxes;
int numBoundingBoxesInUse = 0;

} // namespace

AxisAlignedBB::AxisAlignedBB(double x0, double y0, double z0, double x1, double y1, double z1) : minX(x0), minY(y0), minZ(z0), maxX(x1), maxY(y1), maxZ(z1)
{
}

AxisAlignedBB* AxisAlignedBB::getBoundingBox(double x0, double y0, double z0, double x1, double y1, double z1)
{
    return new AxisAlignedBB(x0, y0, z0, x1, y1, z1);
}

void AxisAlignedBB::clearBoundingBoxes()
{
    boundingBoxes.clear();
    numBoundingBoxesInUse = 0;
}

void AxisAlignedBB::clearBoundingBoxPool()
{
    numBoundingBoxesInUse = 0;
}

AxisAlignedBB* AxisAlignedBB::getBoundingBoxFromPool(double x0, double y0, double z0, double x1, double y1, double z1)
{
    if (numBoundingBoxesInUse >= static_cast<int>(boundingBoxes.size()))
    {
        boundingBoxes.push_back(std::unique_ptr<AxisAlignedBB>(getBoundingBox(0.0, 0.0, 0.0, 0.0, 0.0, 0.0)));
    }
    return boundingBoxes[static_cast<std::size_t>(numBoundingBoxesInUse++)]->setBounds(x0, y0, z0, x1, y1, z1);
}

AxisAlignedBB* AxisAlignedBB::setBounds(double x0, double y0, double z0, double x1, double y1, double z1)
{
    minX = x0;
    minY = y0;
    minZ = z0;
    maxX = x1;
    maxY = y1;
    maxZ = z1;
    return this;
}

AxisAlignedBB* AxisAlignedBB::addCoord(double x, double y, double z)
{
    double d = minX;
    double d1 = minY;
    double d2 = minZ;
    double d3 = maxX;
    double d4 = maxY;
    double d5 = maxZ;
    if (x < 0.0)
    {
        d += x;
    }
    if (x > 0.0)
    {
        d3 += x;
    }
    if (y < 0.0)
    {
        d1 += y;
    }
    if (y > 0.0)
    {
        d4 += y;
    }
    if (z < 0.0)
    {
        d2 += z;
    }
    if (z > 0.0)
    {
        d5 += z;
    }
    return getBoundingBoxFromPool(d, d1, d2, d3, d4, d5);
}

AxisAlignedBB* AxisAlignedBB::expand(double x, double y, double z)
{
    return getBoundingBoxFromPool(minX - x, minY - y, minZ - z, maxX + x, maxY + y, maxZ + z);
}

AxisAlignedBB* AxisAlignedBB::getOffsetBoundingBox(double x, double y, double z)
{
    return getBoundingBoxFromPool(minX + x, minY + y, minZ + z, maxX + x, maxY + y, maxZ + z);
}

double AxisAlignedBB::calculateXOffset(const AxisAlignedBB& other, double offset) const
{
    if (other.maxY <= minY || other.minY >= maxY)
    {
        return offset;
    }
    if (other.maxZ <= minZ || other.minZ >= maxZ)
    {
        return offset;
    }
    if (offset > 0.0 && other.maxX <= minX)
    {
        const double d = minX - other.maxX;
        if (d < offset)
        {
            offset = d;
        }
    }
    if (offset < 0.0 && other.minX >= maxX)
    {
        const double d = maxX - other.minX;
        if (d > offset)
        {
            offset = d;
        }
    }
    return offset;
}

double AxisAlignedBB::calculateYOffset(const AxisAlignedBB& other, double offset) const
{
    if (other.maxX <= minX || other.minX >= maxX)
    {
        return offset;
    }
    if (other.maxZ <= minZ || other.minZ >= maxZ)
    {
        return offset;
    }
    if (offset > 0.0 && other.maxY <= minY)
    {
        const double d = minY - other.maxY;
        if (d < offset)
        {
            offset = d;
        }
    }
    if (offset < 0.0 && other.minY >= maxY)
    {
        const double d = maxY - other.minY;
        if (d > offset)
        {
            offset = d;
        }
    }
    return offset;
}

double AxisAlignedBB::calculateZOffset(const AxisAlignedBB& other, double offset) const
{
    if (other.maxX <= minX || other.minX >= maxX)
    {
        return offset;
    }
    if (other.maxY <= minY || other.minY >= maxY)
    {
        return offset;
    }
    if (offset > 0.0 && other.maxZ <= minZ)
    {
        const double d = minZ - other.maxZ;
        if (d < offset)
        {
            offset = d;
        }
    }
    if (offset < 0.0 && other.minZ >= maxZ)
    {
        const double d = maxZ - other.minZ;
        if (d > offset)
        {
            offset = d;
        }
    }
    return offset;
}

bool AxisAlignedBB::intersectsWith(const AxisAlignedBB& other) const
{
    if (other.maxX <= minX || other.minX >= maxX)
    {
        return false;
    }
    if (other.maxY <= minY || other.minY >= maxY)
    {
        return false;
    }
    return other.maxZ > minZ && other.minZ < maxZ;
}

AxisAlignedBB* AxisAlignedBB::offset(double x, double y, double z)
{
    minX += x;
    minY += y;
    minZ += z;
    maxX += x;
    maxY += y;
    maxZ += z;
    return this;
}

bool AxisAlignedBB::isVecInside(const Vec3D& vec) const
{
    if (vec.xCoord <= minX || vec.xCoord >= maxX)
    {
        return false;
    }
    if (vec.yCoord <= minY || vec.yCoord >= maxY)
    {
        return false;
    }
    return vec.zCoord > minZ && vec.zCoord < maxZ;
}

double AxisAlignedBB::getAverageEdgeLength() const
{
    const double d = maxX - minX;
    const double d1 = maxY - minY;
    const double d2 = maxZ - minZ;
    return (d + d1 + d2) / 3.0;
}

AxisAlignedBB* AxisAlignedBB::contract(double x, double y, double z)
{
    return getBoundingBoxFromPool(minX + x, minY + y, minZ + z, maxX - x, maxY - y, maxZ - z);
}

AxisAlignedBB* AxisAlignedBB::copy()
{
    return getBoundingBoxFromPool(minX, minY, minZ, maxX, maxY, maxZ);
}

MovingObjectPosition* AxisAlignedBB::calculateIntercept(const Vec3D& start, const Vec3D& end) const
{
    Vec3D* vec3d2 = start.getIntermediateWithXValue(end, minX);
    Vec3D* vec3d3 = start.getIntermediateWithXValue(end, maxX);
    Vec3D* vec3d4 = start.getIntermediateWithYValue(end, minY);
    Vec3D* vec3d5 = start.getIntermediateWithYValue(end, maxY);
    Vec3D* vec3d6 = start.getIntermediateWithZValue(end, minZ);
    Vec3D* vec3d7 = start.getIntermediateWithZValue(end, maxZ);
    if (!isVecInYZ(vec3d2))
    {
        vec3d2 = nullptr;
    }
    if (!isVecInYZ(vec3d3))
    {
        vec3d3 = nullptr;
    }
    if (!isVecInXZ(vec3d4))
    {
        vec3d4 = nullptr;
    }
    if (!isVecInXZ(vec3d5))
    {
        vec3d5 = nullptr;
    }
    if (!isVecInXY(vec3d6))
    {
        vec3d6 = nullptr;
    }
    if (!isVecInXY(vec3d7))
    {
        vec3d7 = nullptr;
    }
    Vec3D* vec3d8 = nullptr;
    if (vec3d2 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d2) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d2;
    }
    if (vec3d3 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d3) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d3;
    }
    if (vec3d4 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d4) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d4;
    }
    if (vec3d5 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d5) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d5;
    }
    if (vec3d6 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d6) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d6;
    }
    if (vec3d7 != nullptr && (vec3d8 == nullptr || start.squareDistanceTo(*vec3d7) < start.squareDistanceTo(*vec3d8)))
    {
        vec3d8 = vec3d7;
    }
    if (vec3d8 == nullptr)
    {
        return nullptr;
    }
    int side = -1;
    if (vec3d8 == vec3d2)
    {
        side = 4;
    }
    if (vec3d8 == vec3d3)
    {
        side = 5;
    }
    if (vec3d8 == vec3d4)
    {
        side = 0;
    }
    if (vec3d8 == vec3d5)
    {
        side = 1;
    }
    if (vec3d8 == vec3d6)
    {
        side = 2;
    }
    if (vec3d8 == vec3d7)
    {
        side = 3;
    }
    return new MovingObjectPosition(0, 0, 0, side, vec3d8);
}

bool AxisAlignedBB::isVecInYZ(const Vec3D* vec) const
{
    if (vec == nullptr)
    {
        return false;
    }
    return vec->yCoord >= minY && vec->yCoord <= maxY && vec->zCoord >= minZ && vec->zCoord <= maxZ;
}

bool AxisAlignedBB::isVecInXZ(const Vec3D* vec) const
{
    if (vec == nullptr)
    {
        return false;
    }
    return vec->xCoord >= minX && vec->xCoord <= maxX && vec->zCoord >= minZ && vec->zCoord <= maxZ;
}

bool AxisAlignedBB::isVecInXY(const Vec3D* vec) const
{
    if (vec == nullptr)
    {
        return false;
    }
    return vec->xCoord >= minX && vec->xCoord <= maxX && vec->yCoord >= minY && vec->yCoord <= maxY;
}

void AxisAlignedBB::setBB(const AxisAlignedBB& other)
{
    minX = other.minX;
    minY = other.minY;
    minZ = other.minZ;
    maxX = other.maxX;
    maxY = other.maxY;
    maxZ = other.maxZ;
}

std::string AxisAlignedBB::toString() const
{
    return "box[" + std::to_string(minX) + ", " + std::to_string(minY) + ", " + std::to_string(minZ) + " -> " + std::to_string(maxX) + ", " + std::to_string(maxY) + ", " + std::to_string(maxZ) + "]";
}

} // namespace RevisionEngine::util
