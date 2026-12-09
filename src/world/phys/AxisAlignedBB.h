#pragma once

#include <string>

namespace RevisionEngine::util
{

class MovingObjectPosition;
class Vec3D;

// Axis-aligned bounding box used for collision and picking.
class AxisAlignedBB
{
public:
    double minX;
    double minY;
    double minZ;
    double maxX;
    double maxY;
    double maxZ;

    AxisAlignedBB(double x0, double y0, double z0, double x1, double y1, double z1);

    static AxisAlignedBB* getBoundingBox(double x0, double y0, double z0, double x1, double y1, double z1);
    static void clearBoundingBoxPool();
    static AxisAlignedBB* getBoundingBoxFromPool(double x0, double y0, double z0, double x1, double y1, double z1);

    AxisAlignedBB* setBounds(double x0, double y0, double z0, double x1, double y1, double z1);
    AxisAlignedBB* addCoord(double x, double y, double z);
    AxisAlignedBB* expand(double x, double y, double z);
    AxisAlignedBB* getOffsetBoundingBox(double x, double y, double z);
    double calculateXOffset(const AxisAlignedBB& other, double offset) const;
    double calculateYOffset(const AxisAlignedBB& other, double offset) const;
    double calculateZOffset(const AxisAlignedBB& other, double offset) const;
    bool intersectsWith(const AxisAlignedBB& other) const;
    AxisAlignedBB* offset(double x, double y, double z);
    bool isVecInside(const Vec3D& vec) const;
    double getAverageEdgeLength() const;
    AxisAlignedBB* contract(double x, double y, double z);
    AxisAlignedBB* copy();
    MovingObjectPosition* calculateIntercept(const Vec3D& start, const Vec3D& end) const;
    void setBB(const AxisAlignedBB& other);
    std::string toString() const;

private:
    bool isVecInYZ(const Vec3D* vec) const;
    bool isVecInXZ(const Vec3D* vec) const;
    bool isVecInXY(const Vec3D* vec) const;
};

} // namespace RevisionEngine::util
