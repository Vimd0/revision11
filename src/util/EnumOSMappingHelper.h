#pragma once

#include "util/EnumOS2.h"

namespace RevisionEngine
{

// Maps EnumOS2 values to their platform index.
class EnumOSMappingHelper
{
public:
    inline static int enumOSMappingArray[5] = {1, 2, 3, 4, 0};
};

} // namespace RevisionEngine
