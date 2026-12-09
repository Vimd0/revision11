#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

class BiomeGenEnd : public BiomeGenBase
{
public:
    BiomeGenEnd(int i);

    int getSkyColorByTemp(float f) const override;
};

} // namespace RevisionEngine
