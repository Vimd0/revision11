#pragma once

#include "client/Minecraft.h"
#include "client/GameSettings.h"

namespace RevisionEngine::util::BiomePalette
{
inline constexpr int GRASS = 0x339933;
inline constexpr int FOLIAGE = 0x48b518;
inline constexpr int FOLIAGE_EVERGREEN = 0x619961;
inline constexpr int FOLIAGE_BIRCH = 0x80a755;
inline constexpr int WATER = 0x9999ff;

inline bool usePocketPalette()
{
    const client::Minecraft* mc = client::Minecraft::theMinecraft;
    return mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->biomeColors != 0;
}

} // namespace RevisionEngine::util::BiomePalette
