#pragma once

namespace RevisionEngine
{

enum class EnumStatus
{
    OK,
    NOT_POSSIBLE_HERE,
    NOT_POSSIBLE_NOW,
    TOO_FAR_AWAY,
    OTHER_PROBLEM,
    NOT_SAFE,
    Count
};

inline const char* enumStatusName(EnumStatus status)
{
    switch (status)
    {
        case EnumStatus::OK:
            return "OK";
        case EnumStatus::NOT_POSSIBLE_HERE:
            return "NOT_POSSIBLE_HERE";
        case EnumStatus::NOT_POSSIBLE_NOW:
            return "NOT_POSSIBLE_NOW";
        case EnumStatus::TOO_FAR_AWAY:
            return "TOO_FAR_AWAY";
        case EnumStatus::OTHER_PROBLEM:
            return "OTHER_PROBLEM";
        case EnumStatus::NOT_SAFE:
            return "NOT_SAFE";
        case EnumStatus::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
