#pragma once

#include "world/level/levelgen/GenLayer.h"

namespace RevisionEngine
{

class GenLayerDownfall : public GenLayer
{
public:
    GenLayerDownfall(GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
