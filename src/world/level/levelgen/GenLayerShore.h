#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Replaces land next to water with beach biomes.
class GenLayerShore : public GenLayer
{
public:
    GenLayerShore(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
