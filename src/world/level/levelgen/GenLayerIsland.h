#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Adds island shapes to the biome map.
class GenLayerIsland : public GenLayer
{
public:
    GenLayerIsland(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
