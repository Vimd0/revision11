#pragma once

#include "world/level/EnumWorldType.h"

#include <array>
#include <cstdint>

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class Block;
class ChunkCoordinates;
class ChunkProviderFlat;
class IChunkProvider;
class World;
class WorldChunkManager;

// Describes one dimension: sky, light, spawn and chunk generation.
class WorldProvider
{
public:
    World* worldObj;
    EnumWorldType field_46067_b;
    WorldChunkManager* worldChunkMgr;
    bool isAlternateDimension;
    bool isHellWorld;
    bool hasNoSky;
    std::array<float, 16> lightBrightnessTable;
    int worldType;
    int dayLength;

    WorldProvider();
    virtual ~WorldProvider();

    void registerWorld(World* world);
    virtual void generateLightBrightnessTable();
    virtual void registerWorldChunkManager();
    virtual IChunkProvider* getChunkProvider();
    virtual bool canCoordinateBeSpawn(int i, int j);
    int getDayLength() const
    {
        return dayLength;
    }
    virtual float calculateCelestialAngle(std::int64_t l, float f);
    virtual int func_40470_b(std::int64_t l, float f);
    virtual float* calcSunriseSunsetColors(float f, float f1, bool consolePalette = true);
    virtual RevisionEngine::util::Vec3D getFogColor(float f, float f1);
    virtual bool canRespawnHere();
    static WorldProvider* getProviderForDimension(int i);
    virtual float getCloudHeight();
    virtual bool func_28112_c();
    virtual ChunkCoordinates* getEntrancePortalLocation();
    virtual int func_46066_g();
    virtual bool func_46064_i();
    virtual double func_46065_j();
    virtual bool hasWeather() const;
    virtual int getMusicDimension() const;

private:
    std::array<float, 4> colorsSunriseSunset;
};

} // namespace RevisionEngine
