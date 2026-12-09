#pragma once

#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

#include <functional>

namespace RevisionEngine
{

// Integer block position that can be used as a hash key.
class ChunkPosition
{
public:
    const int x;
    const int y;
    const int z;

    ChunkPosition(int i, int j, int k) : x(i), y(j), z(k)
    {
    }

    ChunkPosition(const RevisionEngine::util::Vec3D& vec3d) : x(RevisionEngine::util::MathHelper::floor_double(vec3d.xCoord)), y(RevisionEngine::util::MathHelper::floor_double(vec3d.yCoord)), z(RevisionEngine::util::MathHelper::floor_double(vec3d.zCoord))
    {
    }

    bool equals(const ChunkPosition& chunkposition) const
    {
        return chunkposition.x == x && chunkposition.y == y && chunkposition.z == z;
    }

    int hashCode() const
    {
        return x * 0x88f9fa + y * 0xef88b + z;
    }

    bool operator==(const ChunkPosition& chunkposition) const
    {
        return equals(chunkposition);
    }
};

} // namespace RevisionEngine

namespace std
{
template <>
struct hash<RevisionEngine::ChunkPosition>
{
    size_t operator()(const RevisionEngine::ChunkPosition& chunkposition) const
    {
        return static_cast<size_t>(chunkposition.hashCode());
    }
};
} // namespace std
