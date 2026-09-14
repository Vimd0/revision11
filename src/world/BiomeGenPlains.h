#pragma once

#include "world/BiomeGenBase.h"

namespace RevisionEngine
{

class BiomeGenPlains : public BiomeGenBase
{
    friend class BiomeGenBase;
protected:
    BiomeGenPlains(int i);
};

} // namespace RevisionEngine
