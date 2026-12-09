#pragma once

#include <array>

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Limits village placement to suitable biomes.
class GenLayerVillageLandscape : public GenLayer
{
public:
    GenLayerVillageLandscape(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;

private:
    std::array<BiomeGenBase*, 6> allowedBiomes;
};

} // namespace RevisionEngine
