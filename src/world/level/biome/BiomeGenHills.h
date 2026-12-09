#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

class BiomeGenHills : public BiomeGenBase
{
    friend class BiomeGenBase;
protected:
    BiomeGenHills(int i);
};

} // namespace RevisionEngine
