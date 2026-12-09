#pragma once

#include "world/level/dimension/WorldProvider.h"

namespace RevisionEngine
{

// The Nether: fixed dim light, lava sea and no natural spawn.
class WorldProviderHell : public WorldProvider
{
public:
    WorldProviderHell();

    void registerWorldChunkManager() override;
    void generateLightBrightnessTable() override;
    IChunkProvider* getChunkProvider() override;
    bool canCoordinateBeSpawn(int i, int j) override;
    float calculateCelestialAngle(std::int64_t l, float f) override;
    bool canRespawnHere() override;
    RevisionEngine::util::Vec3D getFogColor(float f, float f1) override;
};

} // namespace RevisionEngine
