#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Zooms the biome map with Voronoi cell selection.
class GenLayerZoomVoronoi : public GenLayer
{
public:
    GenLayerZoomVoronoi(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
