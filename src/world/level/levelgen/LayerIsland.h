#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Generation layer that seeds the first island shapes.
class LayerIsland : public GenLayer
{
public:
    explicit LayerIsland(std::int64_t l);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
