#pragma once

#include <array>
#include <cstdint>

#include "world/level/EnumWorldType.h"

namespace RevisionEngine
{

// Base class for the biome generation layers.
class GenLayer
{
public:
    static std::array<GenLayer*, 5> func_35497_a(std::int64_t l, EnumWorldType worldType);

    explicit GenLayer(std::int64_t l);
    virtual ~GenLayer() = default;

    virtual void initWorldGenSeed(std::int64_t l);
    void initChunkSeed(std::int64_t l, std::int64_t l1);
    virtual int* getInts(int i, int j, int k, int l) = 0;

protected:
    int nextInt(int i);

    GenLayer* parent = nullptr;

private:
    std::int64_t worldGenSeed;
    std::int64_t chunkSeed;
    std::int64_t baseSeed;
};

} // namespace RevisionEngine
