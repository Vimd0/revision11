#pragma once

#include "world/level/EnumWorldFeature.h"
#include "world/level/EnumWorldSize.h"
#include "world/level/EnumWorldType.h"

#include <cstdint>

namespace RevisionEngine
{

// Options selected when a new world is created.
class WorldSettings
{
public:
    WorldSettings(std::int64_t l, int i, bool flag, bool flag1, EnumWorldType enumworldtype, EnumWorldSize enumworldsize = EnumWorldSize::INFINITE, EnumWorldFeature feature = EnumWorldFeature::DEFAULT) : seed(l), gameType(i), mapFeaturesEnabled(flag), hardcoreEnabled(flag1), field_46108_e(enumworldtype), field_46109_f(enumworldsize), worldFeature(feature)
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

    EnumWorldSize getWorldSize() const
    {
        return field_46109_f;
    }

    EnumWorldFeature getWorldFeature() const
    {
        return worldFeature;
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
    const EnumWorldSize field_46109_f;
    const EnumWorldFeature worldFeature;
    bool bonusChestEnabled = false;
    bool commandsAllowed = false;
};

} // namespace RevisionEngine
