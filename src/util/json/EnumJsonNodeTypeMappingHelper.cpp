#include "util/json/EnumJsonNodeTypeMappingHelper.h"

namespace RevisionEngine
{

int EnumJsonNodeTypeMappingHelper::enumJsonNodeTypeMappingArray(EnumJsonNodeType type)
{
    switch (type)
    {
        case EnumJsonNodeType::ARRAY:
            return 1;
        case EnumJsonNodeType::OBJECT:
            return 2;
        case EnumJsonNodeType::STRING:
            return 3;
        case EnumJsonNodeType::NUMBER:
            return 4;
        case EnumJsonNodeType::JSON_FALSE:
            return 5;
        case EnumJsonNodeType::JSON_TRUE:
            return 6;
        case EnumJsonNodeType::JSON_NULL:
            return 7;
        case EnumJsonNodeType::Count:
            break;
    }
    return 0;
}

} // namespace RevisionEngine
