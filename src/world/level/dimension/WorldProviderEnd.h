#pragma once

#include "world/level/dimension/WorldProvider.h"

namespace RevisionEngine
{

// The End: dark sky, end stone terrain and no weather.
class WorldProviderEnd : public WorldProvider
{
public:
    WorldProviderEnd();

    void registerWorldChunkManager() override;
    IChunkProvider* getChunkProvider() override;
    float calculateCelestialAngle(std::int64_t l, float f) override;
    float* calcSunriseSunsetColors(float f, float f1, bool consolePalette = true) override;
    RevisionEngine::util::Vec3D getFogColor(float f, float f1) override;
    bool func_28112_c() override;
    bool func_46064_i() override;
    bool canRespawnHere() override;
    float getCloudHeight() override;
    bool canCoordinateBeSpawn(int i, int j) override;
    ChunkCoordinates* getEntrancePortalLocation() override;
    int func_46066_g() override;
    bool hasWeather() const override;
    int getMusicDimension() const override;
};

} // namespace RevisionEngine
