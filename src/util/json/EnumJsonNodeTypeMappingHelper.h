#pragma once

#include "util/json/EnumJsonNodeType.h"

namespace RevisionEngine
{

// Maps JSON node type values to their index.
class EnumJsonNodeTypeMappingHelper
{
public:
    static int enumJsonNodeTypeMappingArray(EnumJsonNodeType type);
};

} // namespace RevisionEngine
