#pragma once

#include "world/EnumWorldType.h"

#include <cstdint>

namespace RevisionEngine
{

class WorldSettings
{
public:
    WorldSettings(std::int64_t l, int i, bool flag, bool flag1, EnumWorldType enumworldtype) : seed(l), gameType(i), mapFeaturesEnabled(flag), hardcoreEnabled(flag1), field_46108_e(enumworldtype)
    {
    }

    std::int64_t getSeed() const
    {
        return seed;
    }

    int getGameType() const
    {
        return gameType;
    }

    bool getHardcoreEnabled() const
    {
        return hardcoreEnabled;
    }

    bool isMapFeaturesEnabled() const
    {
        return mapFeaturesEnabled;
    }

    EnumWorldType func_46107_e() const
    {
        return field_46108_e;
    }

    void enableBonusChest()
    {
        bonusChestEnabled = true;
    }

    bool isBonusChestEnabled() const
    {
        return bonusChestEnabled;
    }

    void enableCommands()
    {
        commandsAllowed = true;
    }

    bool areCommandsEnabled() const
    {
        return commandsAllowed;
    }

private:
    const std::int64_t seed;
    const int gameType;
    const bool mapFeaturesEnabled;
    const bool hardcoreEnabled;
    const EnumWorldType field_46108_e;
    bool bonusChestEnabled = false;
    bool commandsAllowed = false;
};

} // namespace RevisionEngine
