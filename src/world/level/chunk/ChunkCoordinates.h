#pragma once

#include <cmath>

namespace RevisionEngine
{

// Integer block position with comparison helpers.
class ChunkCoordinates
{
public:
    int posX;
    int posY;
    int posZ;

    ChunkCoordinates() : posX(0) , posY(0) , posZ(0)
    {
    }
    ChunkCoordinates(int i, int j, int k) : posX(i) , posY(j) , posZ(k)
    {
    }
    ChunkCoordinates(const ChunkCoordinates& chunkcoordinates) : posX(chunkcoordinates.posX) , posY(chunkcoordinates.posY) , posZ(chunkcoordinates.posZ)
    {
    }

    bool equals(const ChunkCoordinates& chunkcoordinates) const
    {
        return posX == chunkcoordinates.posX && posY == chunkcoordinates.posY && posZ == chunkcoordinates.posZ;
    }

    bool operator==(const ChunkCoordinates& chunkcoordinates) const
    {
        return equals(chunkcoordinates);
    }

    int hashCode() const
    {
        return (posX + posZ) << (8 + posY) << 16;
    }

    int compareChunkCoordinate(const ChunkCoordinates& chunkcoordinates) const
    {
        if (posY == chunkcoordinates.posY)
        {
            if (posZ == chunkcoordinates.posZ)
            {
                return posX - chunkcoordinates.posX;
            }
            else
            {
                return posZ - chunkcoordinates.posZ;
            }
        }
        else
        {
            return posY - chunkcoordinates.posY;
        }
    }

    double getSqDistanceTo(int i, int j, int k) const
    {
        int l = posX - i;
        int i1 = posY - j;
        int j1 = posZ - k;
        return std::sqrt(static_cast<double>(l * l + i1 * i1 + j1 * j1));
    }
};

} // namespace RevisionEngine
