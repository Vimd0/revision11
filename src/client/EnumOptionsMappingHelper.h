#pragma once

#include "client/EnumOptions.h"

namespace RevisionEngine
{

// Maps each options row to the index of its value label group.
class EnumOptionsMappingHelper
{
public:
    inline static int enumOptionsMappingHelperArray[17] = {0, 0, 1, 0, 0, 0, 0, 2, 3, 4, 0, 0, 0, 5, 0, 6, 0};
};

} // namespace RevisionEngine
