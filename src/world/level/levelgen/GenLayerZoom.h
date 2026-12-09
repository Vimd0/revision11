#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Zooms the biome map by two.
class GenLayerZoom : public GenLayer
{
public:
    GenLayerZoom(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;

    static GenLayer* func_35515_a(std::int64_t l, GenLayer* genlayer, int i);

protected:
    int func_35516_a(int i, int j);
    int func_35514_b(int i, int j, int k, int l);
};

} // namespace RevisionEngine
