#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Smooths neighboring biome cells.
class GenLayerSmooth : public GenLayer
{
public:
    GenLayerSmooth(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
