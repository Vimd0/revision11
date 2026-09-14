#pragma once

#include "world/GenLayer.h"

namespace RevisionEngine
{

class LayerIsland : public GenLayer
{
public:
    explicit LayerIsland(std::int64_t l);

    int* getInts(int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
