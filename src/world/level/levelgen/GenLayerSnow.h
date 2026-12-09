#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Marks cold biome cells for snow.
class GenLayerSnow : public GenLayer
{
public:
    GenLayerSnow(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
