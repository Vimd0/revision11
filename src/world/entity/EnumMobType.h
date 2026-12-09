#pragma once

namespace RevisionEngine
{

enum class EnumMobType
{
    everything,
    mobs,
    players,
    Count
};

inline const char* enumMobTypeName(EnumMobType type)
{
    switch (type)
    {
        case EnumMobType::everything:
            return "everything";
        case EnumMobType::mobs:
            return "mobs";
        case EnumMobType::players:
            return "players";
        case EnumMobType::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
