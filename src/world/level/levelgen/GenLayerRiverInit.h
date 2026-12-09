#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Seeds the river generation layer.
class GenLayerRiverInit : public GenLayer
{
public:
    GenLayerRiverInit(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
