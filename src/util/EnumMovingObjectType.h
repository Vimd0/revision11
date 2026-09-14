#pragma once

namespace RevisionEngine
{

enum class EnumMovingObjectType
{
    TILE,
    ENTITY,
    Count
};

inline const char* enumMovingObjectTypeName(EnumMovingObjectType type)
{
    switch (type)
    {
        case EnumMovingObjectType::TILE:
            return "TILE";
        case EnumMovingObjectType::ENTITY:
            return "ENTITY";
        case EnumMovingObjectType::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
