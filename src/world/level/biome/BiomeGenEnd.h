#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

// End biome: the floating end island.
class BiomeGenEnd : public BiomeGenBase
{
public:
    BiomeGenEnd(int i);

    int getSkyColorByTemp(float f) const override;
};

} // namespace RevisionEngine
