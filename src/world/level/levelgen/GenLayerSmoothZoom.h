#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Zooms the map with a smoothing pass.
class GenLayerSmoothZoom : public GenLayer
{
public:
    GenLayerSmoothZoom(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;

    static GenLayer* func_35517_a(std::int64_t l, GenLayer* genlayer, int i);
};

} // namespace RevisionEngine
