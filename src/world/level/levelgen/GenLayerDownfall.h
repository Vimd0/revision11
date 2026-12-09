#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Converts climate values into biome downfalls.
class GenLayerDownfall : public GenLayer
{
public:
    GenLayerDownfall(GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
