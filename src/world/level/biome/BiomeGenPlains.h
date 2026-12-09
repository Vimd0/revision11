#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

// Plains biome with tall grass and flowers.
class BiomeGenPlains : public BiomeGenBase
{
    friend class BiomeGenBase;
protected:
    BiomeGenPlains(int i);
};

} // namespace RevisionEngine
