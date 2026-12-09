#pragma once

namespace RevisionEngine
{

enum class EnumAction
{
    none,
    eat,
    drink,
    block,
    bow,
    Count
};

inline const char* enumActionName(EnumAction action)
{
    switch (action)
    {
        case EnumAction::none:
            return "none";
        case EnumAction::eat:
            return "eat";
        case EnumAction::drink:
            return "drink";
        case EnumAction::block:
            return "block";
        case EnumAction::bow:
            return "bow";
        case EnumAction::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
