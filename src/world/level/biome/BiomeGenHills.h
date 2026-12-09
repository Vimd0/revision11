#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

// Hills and extreme hills biomes.
class BiomeGenHills : public BiomeGenBase
{
    friend class BiomeGenBase;
protected:
    BiomeGenHills(int i);
};

} // namespace RevisionEngine
