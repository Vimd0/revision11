#pragma once

#include "world/level/levelgen/MapGenBase.h"

#include <cstdint>

namespace RevisionEngine
{

// Carves the cave systems of the overworld.
class MapGenCaves : public MapGenBase
{
public:
    MapGenCaves();

protected:
    void generateLargeCaveNode(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2);
    void generateCaveNode(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int i1, double d3);
    void recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0) override;
};

} // namespace RevisionEngine

