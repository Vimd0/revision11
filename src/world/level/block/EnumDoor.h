#pragma once

namespace RevisionEngine
{

enum class EnumDoor
{
    OPENING,
    WOOD_DOOR,
    GRATES,
    IRON_DOOR,
    Count
};

inline const char* enumDoorName(EnumDoor door)
{
    switch (door)
    {
        case EnumDoor::OPENING:
            return "OPENING";
        case EnumDoor::WOOD_DOOR:
            return "WOOD_DOOR";
        case EnumDoor::GRATES:
            return "GRATES";
        case EnumDoor::IRON_DOOR:
            return "IRON_DOOR";
        case EnumDoor::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
