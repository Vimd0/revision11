#pragma once

#include "world/GenLayer.h"

namespace RevisionEngine
{

class GenLayerSmooth : public GenLayer
{
public:
    GenLayerSmooth(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
