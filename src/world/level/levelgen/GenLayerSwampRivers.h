#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Adds rivers through swamp biomes.
class GenLayerSwampRivers : public GenLayer
{
public:
    GenLayerSwampRivers(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
