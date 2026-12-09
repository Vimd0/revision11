#pragma once

#include <cstdint>

namespace RevisionEngine
{

// Pending redstone update for one block position.
class RedstoneUpdateInfo
{
public:
    int x;
    int y;
    int z;
    std::int64_t updateTime;

    RedstoneUpdateInfo(int i, int j, int k, std::int64_t l) : x(i), y(j), z(k), updateTime(l)
    {
    }
};

} // namespace RevisionEngine
