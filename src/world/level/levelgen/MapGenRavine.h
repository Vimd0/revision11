#pragma once

#include "world/level/levelgen/MapGenBase.h"

#include <array>
#include <cstdint>

namespace RevisionEngine
{

// Carves ravines into the terrain.
class MapGenRavine : public MapGenBase
{
public:
    MapGenRavine();

protected:
    std::array<float, 1024> field_35627_a;

    void func_35626_a(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int i1, double d3);
    void recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0) override;
};

} // namespace RevisionEngine

