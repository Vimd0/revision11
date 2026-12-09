#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Zooms the biome map with fuzzy cell selection.
class GenLayerZoomFuzzy : public GenLayer
{
public:
    GenLayerZoomFuzzy(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;

protected:
    int choose(int i, int j);
    int choose(int i, int j, int k, int l);
};

} // namespace RevisionEngine
