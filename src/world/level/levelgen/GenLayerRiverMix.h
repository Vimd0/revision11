#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Merges river biomes with the land biomes.
class GenLayerRiverMix : public GenLayer
{
public:
    GenLayerRiverMix(std::int64_t l, GenLayer* genlayer, GenLayer* genlayer1);

    void initWorldGenSeed(std::int64_t l) override;
    int* getInts(int i, int j, int k, int l) override;

private:
    GenLayer* field_35512_b;
    GenLayer* field_35513_c;
};

} // namespace RevisionEngine
