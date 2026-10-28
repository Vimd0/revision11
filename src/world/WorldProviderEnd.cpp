#include "world/WorldProviderEnd.h"
#include "world/BiomeGenBase.h"
#include "block/Block.h"
#include "world/ChunkCoordinates.h"
#include "world/ChunkProviderEnd.h"
#include "block/Material.h"
#include "world/World.h"
#include "world/WorldChunkManagerHell.h"
#include "util/MathHelper.h"
#include "util/Vec3D.h"

namespace RevisionEngine
{

WorldProviderEnd::WorldProviderEnd()
{
}

void WorldProviderEnd::registerWorldChunkManager()
{
    worldChunkMgr = new WorldChunkManagerHell(BiomeGenBase::sky, 0.5f, 0.0f);
    worldType = 1;
    hasNoSky = true;
    isAlternateDimension = true;
}

IChunkProvider* WorldProviderEnd::getChunkProvider()
{
    return new ChunkProviderEnd(worldObj, worldObj->getWorldSeed());
}

float WorldProviderEnd::calculateCelestialAngle(std::int64_t l, float f)
{
    (void)l; (void)f;
    return 0.0f;
}

float* WorldProviderEnd::calcSunriseSunsetColors(float f, float f1, bool consolePalette)
{
    (void)f; (void)f1; (void)consolePalette;
    return nullptr;
}

RevisionEngine::util::Vec3D WorldProviderEnd::getFogColor(float f, float f1)
{
    (void)f1;
    int i = 0x8080a0;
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
    return false;
}

bool WorldProviderEnd::canRespawnHere()
{
    return false;
}

float WorldProviderEnd::getCloudHeight()
{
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
    return new ChunkCoordinates(100, 50, 0);
}

int WorldProviderEnd::func_46066_g()
{
    return 50;
}

} // namespace RevisionEngine
