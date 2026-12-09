#include "world/level/dimension/WorldProvider.h"
#include "client/Minecraft.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/ConsoleColours.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/chunk/ChunkProviderFlat.h"
#include "world/level/chunk/ChunkProviderGenerate.h"
#include "world/level/EnumWorldType.h"
#include "world/level/IChunkProvider.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/WorldChunkManagerHell.h"
#include "world/level/levelgen/WorldGenBeta.h"
#include "world/level/levelgen/WorldGenPocket.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProviderEnd.h"
#include "world/level/dimension/WorldProviderHell.h"
#include "world/level/dimension/WorldProviderSurface.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

#include <cmath>

namespace RevisionEngine
{

WorldProvider::WorldProvider() : worldObj(nullptr), field_46067_b(EnumWorldType::DEFAULT), worldChunkMgr(nullptr), isAlternateDimension(false), isHellWorld(false), hasNoSky(false), lightBrightnessTable({}), worldType(0), dayLength(24000), colorsSunriseSunset({})
{
}

WorldProvider::~WorldProvider()
{
    delete worldChunkMgr;
    worldChunkMgr = nullptr;
}

void WorldProvider::registerWorld(World* world)
{
    worldObj = world;
    field_46067_b = world->getWorldInfo()->func_46133_t();
    // Pocket's NormalDayCycleDimension runs Level::TICKS_PER_DAY = 19200 ticks
    // (16 minutes); Java and beta both use 24000.
    dayLength = world->getWorldInfo()->getWorldFeature() == EnumWorldFeature::POCKET ? 19200 : 24000;
    registerWorldChunkManager();
    generateLightBrightnessTable();
}

void WorldProvider::generateLightBrightnessTable()
{
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket Edition's ramp (Dimension::updateLightRamp) is the same
        // rational curve as beta but addresses sixteen levels, and its
        // ambient term is boosted threefold: level 0 is 0.15 rather than
        // 0.05, and full daylight tops out at 0.9 instead of 1.0.
        const float ambient = 0.05f;
        for (int i = 0; i <= 15; i++)
        {
            const float v = 1.0f - (float)i / 16.0f;
            lightBrightnessTable[i] = ((1.0f - v) / (v * 3.0f + 1.0f)) * (1.0f - ambient) + ambient * 3.0f;
        }
        return;
    }
    // Beta's table kept a 0.05 floor at level 0, so unlit caves and night were
    // dim rather than black; Java 1.1 removed it and starts at 0.0.
    float f = util::EnvironmentMode::isBeta() ? 0.05f : 0.0f;
    for (int i = 0; i <= 15; i++)
    {
        float f1 = 1.0f - (float)i / 15.0f;
        lightBrightnessTable[i] = ((1.0f - f1) / (f1 * 3.0f + 1.0f)) * (1.0f - f) + f;
    }
}

void WorldProvider::registerWorldChunkManager()
{
    switch (worldObj->getWorldInfo()->func_46133_t())
    {
        case EnumWorldType::FLAT:
            worldChunkMgr = new WorldChunkManagerHell(BiomeGenBase::plains, 0.5f, 0.5f);
            break;
        case EnumWorldType::BETA:
            worldChunkMgr = new WorldChunkManagerBeta(worldObj);
            break;
        case EnumWorldType::POCKET:
            worldChunkMgr = new WorldChunkManagerPocket(worldObj);
            break;
        default:
            worldChunkMgr = new WorldChunkManager(worldObj);
            break;
    }
}

IChunkProvider* WorldProvider::getChunkProvider()
{
    switch (field_46067_b)
    {
        case EnumWorldType::FLAT:
            return new ChunkProviderFlat(worldObj, worldObj->getWorldSeed(), worldObj->getWorldInfo()->isMapFeaturesEnabled());
        case EnumWorldType::BETA:
            return new ChunkProviderBeta(worldObj, worldObj->getWorldSeed(), worldObj->getWorldInfo()->isMapFeaturesEnabled());
        case EnumWorldType::POCKET:
            return new ChunkProviderPocket(worldObj, worldObj->getWorldSeed(), worldObj->getWorldInfo()->isMapFeaturesEnabled());
        default:
            return new ChunkProviderGenerate(worldObj, worldObj->getWorldSeed(), worldObj->getWorldInfo()->isMapFeaturesEnabled());
    }
}

bool WorldProvider::canCoordinateBeSpawn(int i, int j)
{
    int k = worldObj->getFirstUncoveredBlock(i, j);
    if (k == 0 || Block::blocksList[static_cast<std::size_t>(k)] == nullptr)
    {
        return false;
    }
    if (field_46067_b == EnumWorldType::BETA)
    {
        // b1.7.3 chose sand columns, unlike the later grass spawn search.
        return k == Block::sand->blockID;
    }
    if (field_46067_b == EnumWorldType::POCKET)
    {
        // Pocket accepted any solid-render top block,
        // excluding liquids and other non-solid decorations.
        return Block::blocksList[static_cast<std::size_t>(k)]->isOpaqueCube();
    }
    return k == Block::grass->blockID;
}

float WorldProvider::calculateCelestialAngle(std::int64_t l, float f)
{
    int i = (int)(l % static_cast<std::int64_t>(dayLength));
    float f1 = ((float)i + f) / static_cast<float>(dayLength) - 0.25f;
    if (f1 < 0.0f)
    {
        f1++;
    }
    if (f1 > 1.0f)
    {
        f1--;
    }
    float f2 = f1;
    f1 = 1.0f - (float)((std::cos((double)f1 * 3.1415926535897931) + 1.0) / 2.0);
    f1 = f2 + (f1 - f2) / 3.0f;
    return f1;
}

int WorldProvider::func_40470_b(std::int64_t l, float f)
{
    (void)f;
    return (int)(l / static_cast<std::int64_t>(dayLength)) % 8;
}

float* WorldProvider::calcSunriseSunsetColors(float f, float f1, bool consolePalette)
{
    (void)f1;
    float f2 = 0.4f;
    float f3 = RevisionEngine::util::MathHelper::cos(f * 3.141593f * 2.0f) - 0.0f;
    float f4 = -0.0f;
    if (f3 >= f4 - f2 && f3 <= f4 + f2)
    {
        float f5 = ((f3 - f4) / f2) * 0.5f + 0.5f;
        float f6 = 1.0f - (1.0f - RevisionEngine::util::MathHelper::sin(f5 * 3.141593f)) * 0.99f;
        f6 *= f6;
        if (consolePalette)
        {
            const int dark = util::ConsoleColours::SKY_DAWN_DARK;
            const int bright = util::ConsoleColours::SKY_DAWN_BRIGHT;
            const float r1 = static_cast<float>((dark >> 16) & 0xff) / 255.0f;
            const float g1 = static_cast<float>((dark >> 8) & 0xff) / 255.0f;
            const float b1 = static_cast<float>(dark & 0xff) / 255.0f;
            const float r2 = static_cast<float>((bright >> 16) & 0xff) / 255.0f;
            const float g2 = static_cast<float>((bright >> 8) & 0xff) / 255.0f;
            const float b2 = static_cast<float>(bright & 0xff) / 255.0f;
            float red = f5 * (r2 - r1) + r1;
            float green = f5 * (g2 - g1) + g1;
            float blue = f5 * (b2 - b1) + b1;
            colorsSunriseSunset[0] = red;
            colorsSunriseSunset[1] = green;
            colorsSunriseSunset[2] = blue;
            colorsSunriseSunset[3] = f6;
        }
        else
        {
            colorsSunriseSunset[0] = f5 * 0.3f + 0.7f;
            colorsSunriseSunset[1] = f5 * f5 * 0.7f + 0.2f;
            colorsSunriseSunset[2] = f5 * f5 * 0.0f + 0.2f;
            colorsSunriseSunset[3] = f6;
        }
        return colorsSunriseSunset.data();
    }
    else
    {
        return nullptr;
    }
}

RevisionEngine::util::Vec3D WorldProvider::getFogColor(float f, float f1)
{
    (void)f1;
    float f2 = RevisionEngine::util::MathHelper::cos(f * 3.141593f * 2.0f) * 2.0f + 0.5f;
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    // Pocket Edition's fog used 0x80daff; Java's wetter 0xc0d8ff
    // arrived with the later sky rewrite.
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket Edition applied the same brightness
        // curve to all three channels instead of the Java blue ramp.
        const float f6 = f2 * 0.94f + 0.06f;
        return RevisionEngine::util::Vec3D(128.0f / 255.0f * f6, 218.0f / 255.0f * f6, f6);
    }
    float f3 = 0.7529412f;
    float f4 = 0.8470588f;
    float f5 = 1.0f;
    f3 *= f2 * 0.94f + 0.06f;
    f4 *= f2 * 0.94f + 0.06f;
    f5 *= f2 * 0.91f + 0.09f;
    return RevisionEngine::util::Vec3D(f3, f4, f5);
}

bool WorldProvider::canRespawnHere()
{
    return true;
}

WorldProvider* WorldProvider::getProviderForDimension(int i)
{
    if (i == -1)
    {
        return new WorldProviderHell();
    }
    if (i == 0)
    {
        return new WorldProviderSurface();
    }
    if (i == 1)
    {
        return new WorldProviderEnd();
    }
    else
    {
        return nullptr;
    }
}

float WorldProvider::getCloudHeight()
{
    // Pocket Edition pinned its flat cloud sheet at y=128,
    // while beta used y=108; neither followed the map height.
    if (util::EnvironmentMode::isPocket())
    {
        return 128.0f;
    }
    if (util::EnvironmentMode::isBeta())
    {
        return 108.0f;
    }
    return (float)worldObj->worldHeight;
}

bool WorldProvider::func_28112_c()
{
    return true;
}

ChunkCoordinates* WorldProvider::getEntrancePortalLocation()
{
    return nullptr;
}

int WorldProvider::func_46066_g()
{
    if (field_46067_b == EnumWorldType::FLAT)
    {
        return 4;
    }
    else
    {
        return worldObj->worldHeight / 2;
    }
}

bool WorldProvider::func_46064_i()
{
    return field_46067_b != EnumWorldType::FLAT && !hasNoSky;
}

bool WorldProvider::hasWeather() const
{
    return !hasNoSky;
}

int WorldProvider::getMusicDimension() const
{
    return worldType;
}

double WorldProvider::func_46065_j()
{
    return field_46067_b != EnumWorldType::FLAT ? 0.03125 : 1.0;
}

} // namespace RevisionEngine
