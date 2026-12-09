#pragma once

#include <string>

namespace RevisionEngine::util
{

class Vec3D
{
public:
    double xCoord;
    double yCoord;
    double zCoord;

    Vec3D(double x, double y, double z);

    static Vec3D* createVectorHelper(double x, double y, double z);
    static void clearVectorList();
    static void initialize();
    static Vec3D* createVector(double x, double y, double z);

    Vec3D* setComponents(double x, double y, double z);
    Vec3D* subtract(const Vec3D& other);
    Vec3D* normalize();
    double dotProduct(const Vec3D& other) const;
    Vec3D* crossProduct(const Vec3D& other);
    Vec3D* addVector(double x, double y, double z);
    double distanceTo(const Vec3D& other) const;
    double squareDistanceTo(const Vec3D& other) const;
    double squareDistanceTo(double x, double y, double z) const;
    double lengthVector() const;
    Vec3D* getIntermediateWithXValue(const Vec3D& other, double x) const;
    Vec3D* getIntermediateWithYValue(const Vec3D& other, double y) const;
    Vec3D* getIntermediateWithZValue(const Vec3D& other, double z) const;
    void rotateAroundX(float f);
    void rotateAroundY(float f);
    std::string toString() const;
};

} // namespace RevisionEngine::util
