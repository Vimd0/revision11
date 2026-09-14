#pragma once

#include "world/GenLayer.h"

namespace RevisionEngine
{

class GenLayerRiver : public GenLayer
{
public:
    GenLayerRiver(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
