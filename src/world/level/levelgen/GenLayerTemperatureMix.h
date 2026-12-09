#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Mixes temperatures from two parent layers.
class GenLayerTemperatureMix : public GenLayer
{
public:
    GenLayerTemperatureMix(GenLayer* genlayer, GenLayer* genlayer1, int i);

    int* getInts(int i, int j, int k, int l) override;

private:
    GenLayer* field_35505_b;
    int field_35506_c;
};

} // namespace RevisionEngine
