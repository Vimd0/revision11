#pragma once

#include "world/BiomeGenBase.h"

namespace RevisionEngine
{

class BiomeGenHills : public BiomeGenBase
{
    friend class BiomeGenBase;
protected:
    BiomeGenHills(int i);
};

} // namespace RevisionEngine
