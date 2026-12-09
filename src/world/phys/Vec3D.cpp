#include "world/phys/Vec3D.h"

#include "util/MathHelper.h"

#include <cstddef>
#include <memory>
#include <vector>
using RevisionEngine::util::MathHelper;

namespace RevisionEngine::util
{

namespace
{

std::vector<std::unique_ptr<Vec3D>> vectorList;
std::size_t nextVector = 0;

} // namespace

Vec3D::Vec3D(double x, double y, double z)
{
    if (x == -0.0)
    {
        x = 0.0;
    }
    if (y == -0.0)
    {
        y = 0.0;
    }
    if (z == -0.0)
    {
        z = 0.0;
    }
    xCoord = x;
    yCoord = y;
    zCoord = z;
}

Vec3D* Vec3D::createVectorHelper(double x, double y, double z)
{
    return new Vec3D(x, y, z);
}

void Vec3D::clearVectorList()
{
    vectorList.clear();
    nextVector = 0;
}

void Vec3D::initialize()
{
    nextVector = 0;
}

Vec3D* Vec3D::createVector(double x, double y, double z)
{
    if (nextVector >= vectorList.size())
    {
        vectorList.push_back(std::unique_ptr<Vec3D>(createVectorHelper(0.0, 0.0, 0.0)));
    }
    return vectorList[nextVector++]->setComponents(x, y, z);
}

Vec3D* Vec3D::setComponents(double x, double y, double z)
{
    xCoord = x;
    yCoord = y;
    zCoord = z;
    return this;
}

Vec3D* Vec3D::subtract(const Vec3D& other)
{
    return createVector(other.xCoord - xCoord, other.yCoord - yCoord, other.zCoord - zCoord);
}

Vec3D* Vec3D::normalize()
{
    const double d = MathHelper::sqrt_double(xCoord * xCoord + yCoord * yCoord + zCoord * zCoord);
    if (d < 0.0001)
    {
        return createVector(0.0, 0.0, 0.0);
    }
    return createVector(xCoord / d, yCoord / d, zCoord / d);
}

double Vec3D::dotProduct(const Vec3D& other) const
{
    return xCoord * other.xCoord + yCoord * other.yCoord + zCoord * other.zCoord;
}

Vec3D* Vec3D::crossProduct(const Vec3D& other)
{
    return createVector(yCoord * other.zCoord - zCoord * other.yCoord, zCoord * other.xCoord - xCoord * other.zCoord, xCoord * other.yCoord - yCoord * other.xCoord);
}

Vec3D* Vec3D::addVector(double x, double y, double z)
{
    return createVector(xCoord + x, yCoord + y, zCoord + z);
}

double Vec3D::distanceTo(const Vec3D& other) const
{
    const double d = other.xCoord - xCoord;
    const double d1 = other.yCoord - yCoord;
    const double d2 = other.zCoord - zCoord;
    return static_cast<double>(MathHelper::sqrt_double(d * d + d1 * d1 + d2 * d2));
}

double Vec3D::squareDistanceTo(const Vec3D& other) const
{
    const double d = other.xCoord - xCoord;
    const double d1 = other.yCoord - yCoord;
    const double d2 = other.zCoord - zCoord;
    return d * d + d1 * d1 + d2 * d2;
}

double Vec3D::squareDistanceTo(double x, double y, double z) const
{
    const double d = x - xCoord;
    const double d1 = y - yCoord;
    const double d2 = z - zCoord;
    return d * d + d1 * d1 + d2 * d2;
}

double Vec3D::lengthVector() const
{
    return static_cast<double>(MathHelper::sqrt_double(xCoord * xCoord + yCoord * yCoord + zCoord * zCoord));
}

Vec3D* Vec3D::getIntermediateWithXValue(const Vec3D& other, double x) const
{
    const double d1 = other.xCoord - xCoord;
    const double d2 = other.yCoord - yCoord;
    const double d3 = other.zCoord - zCoord;
    if (d1 * d1 < 1.0000000116860974E-007)
    {
        return nullptr;
    }
    const double d4 = (x - xCoord) / d1;
    if (d4 < 0.0 || d4 > 1.0)
    {
        return nullptr;
    }
    return createVector(xCoord + d1 * d4, yCoord + d2 * d4, zCoord + d3 * d4);
}

Vec3D* Vec3D::getIntermediateWithYValue(const Vec3D& other, double y) const
{
    const double d1 = other.xCoord - xCoord;
    const double d2 = other.yCoord - yCoord;
    const double d3 = other.zCoord - zCoord;
    if (d2 * d2 < 1.0000000116860974E-007)
    {
        return nullptr;
    }
    const double d4 = (y - yCoord) / d2;
    if (d4 < 0.0 || d4 > 1.0)
    {
        return nullptr;
    }
    return createVector(xCoord + d1 * d4, yCoord + d2 * d4, zCoord + d3 * d4);
}

Vec3D* Vec3D::getIntermediateWithZValue(const Vec3D& other, double z) const
{
    const double d1 = other.xCoord - xCoord;
    const double d2 = other.yCoord - yCoord;
    const double d3 = other.zCoord - zCoord;
    if (d3 * d3 < 1.0000000116860974E-007)
    {
        return nullptr;
    }
    const double d4 = (z - zCoord) / d3;
    if (d4 < 0.0 || d4 > 1.0)
    {
        return nullptr;
    }
    return createVector(xCoord + d1 * d4, yCoord + d2 * d4, zCoord + d3 * d4);
}

void Vec3D::rotateAroundX(float f)
{
    const float f1 = MathHelper::cos(f);
    const float f2 = MathHelper::sin(f);
    const double d = xCoord;
    const double d1 = yCoord * static_cast<double>(f1) + zCoord * static_cast<double>(f2);
    const double d2 = zCoord * static_cast<double>(f1) - yCoord * static_cast<double>(f2);
    xCoord = d;
    yCoord = d1;
    zCoord = d2;
}

void Vec3D::rotateAroundY(float f)
{
    const float f1 = MathHelper::cos(f);
    const float f2 = MathHelper::sin(f);
    const double d = xCoord * static_cast<double>(f1) + zCoord * static_cast<double>(f2);
    const double d1 = yCoord;
    const double d2 = zCoord * static_cast<double>(f1) - xCoord * static_cast<double>(f2);
    xCoord = d;
    yCoord = d1;
    zCoord = d2;
}

std::string Vec3D::toString() const
{
    return "(" + std::to_string(xCoord) + ", " + std::to_string(yCoord) + ", " + std::to_string(zCoord) + ")";
}

} // namespace RevisionEngine::util
