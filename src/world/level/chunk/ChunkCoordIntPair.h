#pragma once

#include "world/level/chunk/ChunkPosition.h"

#include <cstdint>
#include <string>

namespace RevisionEngine
{

// Chunk X and Z coordinates with a packed hash key.
class ChunkCoordIntPair
{
public:
    const int chunkXPos;
    const int chunkZPos;

    ChunkCoordIntPair(int i, int j) : chunkXPos(i), chunkZPos(j)
    {
    }

    static std::int64_t chunkXZ2Int(int i, int j)
    {
        std::uint64_t l = static_cast<std::uint32_t>(i);
        std::uint64_t l1 = static_cast<std::uint32_t>(j);
        return static_cast<std::int64_t>(l | l1 << 32);
    }

    int hashCode() const
    {
        std::uint64_t l = static_cast<std::uint64_t>(chunkXZ2Int(chunkXPos, chunkZPos));
        int i = static_cast<int>(l);
        int j = static_cast<int>(l >> 32);
        return i ^ j;
    }

    bool equals(const ChunkCoordIntPair& chunkcoordintpair) const
    {
        return chunkcoordintpair.chunkXPos == chunkXPos && chunkcoordintpair.chunkZPos == chunkZPos;
    }

    bool operator==(const ChunkCoordIntPair& chunkcoordintpair) const
    {
        return equals(chunkcoordintpair);
    }

    int func_40735_a() const
    {
        return (chunkXPos << 4) + 8;
    }

    int func_40736_b() const
    {
        return (chunkZPos << 4) + 8;
    }

    ChunkPosition func_40737_a(int i) const
    {
        return ChunkPosition(func_40735_a(), i, func_40736_b());
    }

    std::string toString() const
    {
        return std::string("[") + std::to_string(chunkXPos) + ", " + std::to_string(chunkZPos) + "]";
    }
};

} // namespace RevisionEngine
