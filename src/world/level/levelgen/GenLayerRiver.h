#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Carves river biomes into the map.
class GenLayerRiver : public GenLayer
{
public:
    GenLayerRiver(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
