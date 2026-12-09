#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Adds mushroom islands to the biome map.
class GenLayerMushroomIsland : public GenLayer
{
public:
    GenLayerMushroomIsland(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
