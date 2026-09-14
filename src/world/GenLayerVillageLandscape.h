#pragma once

#include <array>

#include "world/BiomeGenBase.h"
#include "world/GenLayer.h"

namespace RevisionEngine
{

class GenLayerVillageLandscape : public GenLayer
{
public:
    GenLayerVillageLandscape(std::int64_t l, GenLayer* genlayer);

    int* getInts(int i, int j, int k, int l) override;

private:
    std::array<BiomeGenBase*, 6> allowedBiomes;
};

} // namespace RevisionEngine
