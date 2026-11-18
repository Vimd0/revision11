#include "world/WorldProviderHell.h"
#include "world/BiomeGenBase.h"
#include "world/ChunkProviderHell.h"
#include "world/EnumWorldType.h"
#include "world/World.h"
#include "world/WorldChunkManagerHell.h"
#include "world/WorldGenPocket.h"
#include "world/WorldInfo.h"
#include "util/Vec3D.h"

namespace RevisionEngine
{

WorldProviderHell::WorldProviderHell()
{
}

void WorldProviderHell::registerWorldChunkManager()
{
    worldChunkMgr = new WorldChunkManagerHell(BiomeGenBase::hell, 1.0f, 0.0f);
    isAlternateDimension = true;
    isHellWorld = true;
    hasNoSky = true;
    worldType = -1;
}

RevisionEngine::util::Vec3D WorldProviderHell::getFogColor(float f, float f1)
{
    (void)f; (void)f1;
    return RevisionEngine::util::Vec3D(0.20000000298023224, 0.029999999329447746, 0.029999999329447746);
}

void WorldProviderHell::generateLightBrightnessTable()
{
    float f = 0.1f;
    for (int i = 0; i <= 15; i++)
    {
        float f1 = 1.0f - (float)i / 15.0f;
        lightBrightnessTable[i] = ((1.0f - f1) / (f1 * 3.0f + 1.0f)) * (1.0f - f) + f;
    }
}

IChunkProvider* WorldProviderHell::getChunkProvider()
{
    if (worldObj->getWorldInfo()->func_46133_t() == EnumWorldType::POCKET)
    {
        return new ChunkProviderPocket(worldObj, worldObj->getWorldSeed(), false, PocketDimensionStyle::NETHER);
    }
    // The beta client's Nether is the existing b1.7.3 generator; the provider
    // only has to suppress the later fortress pass for that world type.
    return new ChunkProviderHell(worldObj, worldObj->getWorldSeed());
}

bool WorldProviderHell::canCoordinateBeSpawn(int i, int j)
{
    (void)i; (void)j;
    return false;
}

float WorldProviderHell::calculateCelestialAngle(std::int64_t l, float f)
{
    (void)l; (void)f;
    return 0.5f;
}

bool WorldProviderHell::canRespawnHere()
{
    return false;
}

} // namespace RevisionEngine
