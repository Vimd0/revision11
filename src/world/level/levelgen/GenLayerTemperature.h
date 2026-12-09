#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

// Converts climate values into temperatures.
class GenLayerTemperature : public GenLayer
{
public:
    GenLayerTemperature(GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
