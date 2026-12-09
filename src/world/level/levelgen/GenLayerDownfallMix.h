#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Mixes downfalls from two parent layers.
class GenLayerDownfallMix : public GenLayer
{
public:
    GenLayerDownfallMix(GenLayer* genlayer, GenLayer* genlayer1, int i);

    int* getInts(int i, int j, int k, int l) override;

private:
    GenLayer* field_35507_b;
    int field_35508_c;
};

} // namespace RevisionEngine
