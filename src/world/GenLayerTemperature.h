#pragma once

#include "world/GenLayer.h"

namespace RevisionEngine
{

class GenLayerTemperature : public GenLayer
{
public:
    GenLayerTemperature(GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
