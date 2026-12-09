#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Adds hills and variants to the biome map.
class GenLayerHills : public GenLayer
{
public:
    GenLayerHills(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
