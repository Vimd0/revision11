#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine
{

enum class ClimateBiomeKind
{
    BETA_RAINFOREST,
    BETA_SWAMPLAND,
    BETA_SEASONAL_FOREST,
    BETA_FOREST,
    BETA_SAVANNA,
    BETA_SHRUBLAND,
    BETA_TAIGA,
    BETA_DESERT,
    BETA_PLAINS,
    BETA_ICE_DESERT,
    BETA_TUNDRA,

    POCKET_RAINFOREST,
    POCKET_SWAMPLAND,
    POCKET_SEASONAL_FOREST,
    POCKET_FOREST,
    POCKET_SAVANNA,
    POCKET_SHRUBLAND,
    POCKET_TAIGA,
    POCKET_DESERT,
    POCKET_PLAINS,
    POCKET_ICE_DESERT,
    POCKET_TUNDRA
};

// Biome with custom temperature, rainfall and height values.
class ClimateBiome : public BiomeGenBase
{
public:
    ClimateBiome(int id, ClimateBiomeKind kind, const char* name, int colour, int leafColour, int top, int filler, float temperature, float rainfall) : BiomeGenBase(id), kind(kind)
    {
        biomeName = name;
        color = colour;
        field_6502_q = leafColour;
        topBlock = static_cast<std::int8_t>(top);
        fillerBlock = static_cast<std::int8_t>(filler);
        this->temperature = temperature;
        this->rainfall = rainfall;

        // The old climate tables used the same snowy-biome rule as beta:
        // Taiga, Ice Desert and Tundra receive snow; the deserts never rain.
        if (kind == ClimateBiomeKind::BETA_TAIGA || kind == ClimateBiomeKind::BETA_ICE_DESERT || kind == ClimateBiomeKind::BETA_TUNDRA || kind == ClimateBiomeKind::POCKET_TAIGA || kind == ClimateBiomeKind::POCKET_ICE_DESERT || kind == ClimateBiomeKind::POCKET_TUNDRA)
        {
            setSnowfallEnabled(true);
        }
        if (kind == ClimateBiomeKind::BETA_DESERT || kind == ClimateBiomeKind::BETA_ICE_DESERT || kind == ClimateBiomeKind::POCKET_DESERT || kind == ClimateBiomeKind::POCKET_ICE_DESERT)
        {
            setRainfallEnabled(false);
        }
    }

    int getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k) override;

    ClimateBiomeKind kind;
};

} // namespace RevisionEngine
