#pragma once

#include <cstdint>
#include <string>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class BiomeGenBase;
class Entity;
class EnumCreatureType;
class World;

// Spawns hostile and peaceful mobs in loaded chunks.
class SpawnerAnimals
{
public:
    static int performSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs);
    static int performBetaSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs);
    static int performBetaEndGiantSpawning(World* world, bool spawnHostileMobs);
    static int performPocketSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs);
    static bool attackSleepingPlayers(World* world);
    static void onWorldUnloaded(World* world);
    static void func_35957_a(World* world, BiomeGenBase* biome, int chunkX, int chunkZ, int sizeX, int sizeZ, util::Random& random);

private:
    static int countEntities(World* world, EnumCreatureType* type);
    static std::string entityClassToString(const void* entityClass);
};

} // namespace RevisionEngine
