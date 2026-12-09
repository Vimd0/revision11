#pragma once

namespace RevisionEngine
{

enum class EnumJsonNodeType
{
    OBJECT,
    ARRAY,
    STRING,
    NUMBER,
    JSON_TRUE,
    JSON_FALSE,
    JSON_NULL,
    Count
};

inline const char* enumJsonNodeTypeName(EnumJsonNodeType type)
{
    switch (type)
    {
        case EnumJsonNodeType::OBJECT:
            return "OBJECT";
        case EnumJsonNodeType::ARRAY:
            return "ARRAY";
        case EnumJsonNodeType::STRING:
            return "STRING";
        case EnumJsonNodeType::NUMBER:
            return "NUMBER";
        case EnumJsonNodeType::JSON_TRUE:
            return "TRUE";
        case EnumJsonNodeType::JSON_FALSE:
            return "FALSE";
        case EnumJsonNodeType::JSON_NULL:
            return "NULL";
        case EnumJsonNodeType::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
