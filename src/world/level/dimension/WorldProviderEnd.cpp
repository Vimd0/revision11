#include "world/level/dimension/WorldProviderEnd.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/chunk/ChunkProviderEnd.h"
#include "world/level/material/Material.h"
#include "world/level/EnumWorldType.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManagerHell.h"
#include "world/level/levelgen/WorldGenBeta.h"
#include "world/level/levelgen/WorldGenPocket.h"
#include "world/level/WorldInfo.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

WorldProviderEnd::WorldProviderEnd()
{
}

void WorldProviderEnd::registerWorldChunkManager()
{
    const EnumWorldType type = worldObj->getWorldInfo()->func_46133_t();
    if (type == EnumWorldType::BETA)
    {
        worldChunkMgr = new WorldChunkManagerBeta(worldObj);
    }
    else if (type == EnumWorldType::POCKET)
    {
        // Pocket's End keeps the standard End biome, Enderman list and
        // BiomeEndDecorator; only its terrain source becomes Pocket-driven.
        worldChunkMgr = new WorldChunkManagerHell(BiomeGenBase::sky, 0.5f, 0.0f);
    }
    else
    {
        worldChunkMgr = new WorldChunkManagerHell(BiomeGenBase::sky, 0.5f, 0.0f);
    }
    worldType = 1;
    // Beta's End is a set of overworld-biome sky islands: it keeps the normal
    // Beta sky, sun and cloud pass instead of the later End's black sky.
    hasNoSky = type != EnumWorldType::BETA;
    isAlternateDimension = true;
}

IChunkProvider* WorldProviderEnd::getChunkProvider()
{
    const EnumWorldType type = worldObj->getWorldInfo()->func_46133_t();
    if (type == EnumWorldType::BETA)
    {
        return new ChunkProviderBeta(worldObj, worldObj->getWorldSeed(), false, BetaDimensionStyle::END);
    }
    if (type == EnumWorldType::POCKET)
    {
        return new ChunkProviderPocket(worldObj, worldObj->getWorldSeed(), false, PocketDimensionStyle::END);
    }
    return new ChunkProviderEnd(worldObj, worldObj->getWorldSeed());
}

float WorldProviderEnd::calculateCelestialAngle(std::int64_t l, float f)
{
    // Beta's End shares the overworld's copied WorldInfo and clock. Let the
    // normal sky provider move the sun and step skylight instead of pinning
    // this dimension at noon. The later End keeps its fixed celestial angle.
    if (field_46067_b == EnumWorldType::BETA)
    {
        return WorldProvider::calculateCelestialAngle(l, f);
    }
    (void)l; (void)f;
    return 0.0f;
}

bool WorldProviderEnd::hasWeather() const
{
    // Beta's End keeps its sky and skylight, so it cannot use hasNoSky to opt
    // out of weather. Weather is still an overworld feature and must not run
    // or render in the sky-island dimension (wouldn't make sense logically anyway).
    return field_46067_b != EnumWorldType::BETA && WorldProvider::hasWeather();
}

int WorldProviderEnd::getMusicDimension() const
{
    // Beta's End uses the overworld playlist, and passing 0 keeps the track
    // that was already playing instead of restarting it on dimension change.
    return field_46067_b == EnumWorldType::BETA ? 0 : WorldProvider::getMusicDimension();
}

float* WorldProviderEnd::calcSunriseSunsetColors(float f, float f1, bool consolePalette)
{
    if (worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
    {
        return WorldProvider::calcSunriseSunsetColors(f, f1, consolePalette);
    }
    (void)f; (void)f1; (void)consolePalette;
    return nullptr;
}

RevisionEngine::util::Vec3D WorldProviderEnd::getFogColor(float f, float f1)
{
    if (worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
    {
        return WorldProvider::getFogColor(f, f1);
    }
    (void)f1;
    int i = 0xa080a0; // Console
    float f2 = RevisionEngine::util::MathHelper::cos(f * 3.141593f * 2.0f) * 2.0f + 0.5f;
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    float f3 = (float)(i >> 16 & 0xff) / 255.0f;
    float f4 = (float)(i >> 8 & 0xff) / 255.0f;
    float f5 = (float)(i & 0xff) / 255.0f;
    f3 *= f2 * 0.0f + 0.15f;
    f4 *= f2 * 0.0f + 0.15f;
    f5 *= f2 * 0.0f + 0.15f;
    return RevisionEngine::util::Vec3D(f3, f4, f5);
}

bool WorldProviderEnd::func_28112_c()
{
    if (worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
    {
        return WorldProvider::func_28112_c();
    }
    return false;
}

bool WorldProviderEnd::func_46064_i()
{
    // Beta's End has open void below its sky islands, but it must not draw the
    // overworld's depth fog: that darkens the clear sky and spawns the
    // "depthsuspend" void particles near the bottom of the world. This also
    // disables the shortened void-fog distance in EntityRenderer::setupFog.
    if (worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
    {
        return false;
    }
    return WorldProvider::func_46064_i();
}

bool WorldProviderEnd::canRespawnHere()
{
    return false;
}

float WorldProviderEnd::getCloudHeight()
{
    // WorldProviderSky uses 8.0F: the sky island plane sits above the clouds,
    // unlike the Beta overworld's normal cloud height.
    return 8.0f;
}

bool WorldProviderEnd::canCoordinateBeSpawn(int i, int j)
{
    int k = worldObj->getFirstUncoveredBlock(i, j);
    if (k == 0)
    {
        return false;
    }
    return Block::blocksList[k]->blockMaterial->getIsSolid();
}

ChunkCoordinates* WorldProviderEnd::getEntrancePortalLocation()
{
    if (worldObj != nullptr &&
        worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
    {
        // Beta's End entry gets the standard obsidian pad when the teleporter arrives.
        const int center = worldObj->getWorldCenterBlock();
        const int surface = worldObj->getTopSolidOrLiquidBlock(center, center);
        return new ChunkCoordinates(center, surface > 0 ? surface : 96, center);
    }
    if (worldObj != nullptr &&
        worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::POCKET)
    {
        // The standard End podium, pillars and Dragon are centred on the
        // world origin. The platform starts above the island so entering the
        // dimension never places the player inside End stone.
        return new ChunkCoordinates(0, 70, 0);
    }
    if (worldObj != nullptr && worldObj->isFiniteWorld())
    {
        const int center = worldObj->getWorldCenterBlock();
        return new ChunkCoordinates(center, 50, center);
    }
    return new ChunkCoordinates(100, 50, 0);
}

int WorldProviderEnd::func_46066_g()
{
    return 50;
}

} // namespace RevisionEngine
