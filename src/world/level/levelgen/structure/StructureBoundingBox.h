#pragma once

#include <algorithm>
#include <string>

namespace RevisionEngine
{

// Axis-aligned box used to place and clip structure pieces.
class StructureBoundingBox
{
public:
    int minX;
    int minY;
    int minZ;
    int maxX;
    int maxY;
    int maxZ;

    StructureBoundingBox()
    {
    }

    static StructureBoundingBox getNewBoundingBox()
    {
        return StructureBoundingBox(0x7fffffff, 0x7fffffff, 0x7fffffff, static_cast<int>(0x80000000U), static_cast<int>(0x80000000U), static_cast<int>(0x80000000U));
    }

    static StructureBoundingBox getComponentToAddBoundingBox(int i, int j, int k, int l, int i1, int j1, int k1, int l1, int i2, int j2)
    {
        switch (j2)
        {
            default:
                return StructureBoundingBox(i + l, j + i1, k + j1, ((i + k1) - 1) + l, ((j + l1) - 1) + i1, ((k + i2) - 1) + j1);
            case 2:
                return StructureBoundingBox(i + l, j + i1, (k - i2) + 1 + j1, ((i + k1) - 1) + l, ((j + l1) - 1) + i1, k + j1);
            case 0:
                return StructureBoundingBox(i + l, j + i1, k + j1, ((i + k1) - 1) + l, ((j + l1) - 1) + i1, ((k + i2) - 1) + j1);
            case 1:
                return StructureBoundingBox((i - i2) + 1 + j1, j + i1, k + l, i + j1, ((j + l1) - 1) + i1, ((k + k1) - 1) + l);
            case 3:
                return StructureBoundingBox(i + j1, j + i1, k + l, ((i + i2) - 1) + j1, ((j + l1) - 1) + i1, ((k + k1) - 1) + l);
        }
    }

    StructureBoundingBox(const StructureBoundingBox& structureboundingbox) : minX(structureboundingbox.minX), minY(structureboundingbox.minY), minZ(structureboundingbox.minZ), maxX(structureboundingbox.maxX), maxY(structureboundingbox.maxY), maxZ(structureboundingbox.maxZ)
    {
    }

    StructureBoundingBox(int i, int j, int k, int l, int i1, int j1) : minX(i), minY(j), minZ(k), maxX(l), maxY(i1), maxZ(j1)
    {
    }

    StructureBoundingBox(int i, int j, int k, int l) : minX(i), minY(1), minZ(j), maxX(k), maxY(512), maxZ(l)
    {
    }

    bool intersectsWith(const StructureBoundingBox& structureboundingbox) const
    {
        return maxX >= structureboundingbox.minX && minX <= structureboundingbox.maxX && maxZ >= structureboundingbox.minZ && minZ <= structureboundingbox.maxZ && maxY >= structureboundingbox.minY && minY <= structureboundingbox.maxY;
    }

    bool isInsideStructureBB(int i, int j, int k, int l) const
    {
        return maxX >= i && minX <= k && maxZ >= j && minZ <= l;
    }

    void resizeBoundingBoxTo(const StructureBoundingBox& structureboundingbox)
    {
        minX = std::min(minX, structureboundingbox.minX);
        minY = std::min(minY, structureboundingbox.minY);
        minZ = std::min(minZ, structureboundingbox.minZ);
        maxX = std::max(maxX, structureboundingbox.maxX);
        maxY = std::max(maxY, structureboundingbox.maxY);
        maxZ = std::max(maxZ, structureboundingbox.maxZ);
    }

    void offset(int i, int j, int k)
    {
        minX += i;
        minY += j;
        minZ += k;
        maxX += i;
        maxY += j;
        maxZ += k;
    }

    bool isVecInside(int i, int j, int k) const
    {
        return i >= minX && i <= maxX && k >= minZ && k <= maxZ && j >= minY && j <= maxY;
    }

    int getXSize() const
    {
        return (maxX - minX) + 1;
    }

    int getYSize() const
    {
        return (maxY - minY) + 1;
    }

    int getZSize() const
    {
        return (maxZ - minZ) + 1;
    }

    int func_40597_e() const
    {
        return minX + ((maxX - minX) + 1) / 2;
    }

    int func_40596_f() const
    {
        return minY + ((maxY - minY) + 1) / 2;
    }

    int func_40598_g() const
    {
        return minZ + ((maxZ - minZ) + 1) / 2;
    }

    std::string toString() const
    {
        return "(" + std::to_string(minX) + ", " + std::to_string(minY) + ", " + std::to_string(minZ) + "; " + std::to_string(maxX) + ", " + std::to_string(maxY) + ", " + std::to_string(maxZ) + ")";
    }
};

} // namespace RevisionEngine
