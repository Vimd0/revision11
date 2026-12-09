#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"

#include <memory>
#include "world/level/levelgen/PocketContent.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/biome/ClimateBiome.h"
#include "world/level/levelgen/WorldGenBeta.h"
#include "world/level/levelgen/WorldGenPocket.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockFluid.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCache.h"
#include "world/level/chunk/ChunkProvider.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/EnumWorldType.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityFishHook.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/Explosion.h"
#include "world/level/IChunkLoader.h"
#include "world/level/IChunkProvider.h"
#include "world/level/chunk/ChunkProviderLoadOrGenerate.h"
#include "client/gui/IProgressUpdate.h"
#include "world/level/storage/ISaveHandler.h"
#include "world/level/IWorldAccess.h"
#include "world/level/storage/MapStorage.h"
#include "world/level/material/Material.h"
#include "world/level/NextTickListEntry.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/pathfinder/PathFinder.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/SpawnerAnimals.h"
#include "world/level/chunk/storage/ThreadedFileIOBase.h"
#include "world/level/block/entity/TileEntity.h"
#include "util/weighted/WeightedRandom.h"
#include "util/weighted/WeightedRandomChoice.h"
#include "util/weighted/WeightedRandomChestContent.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/chunk/ChunkProviderClient.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/level/levelgen/WorldGeneratorBonusChest.h"
#include "world/level/storage/WorldSavedData.h"
#include "util/EnvironmentMode.h"
#include "world/level/WorldSettings.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Profiler.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <stdexcept>
#include <string>
#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::AxisAlignedBB;
using RevisionEngine::util::MathHelper;
using RevisionEngine::util::MovingObjectPosition;
using RevisionEngine::util::Profiler;
using RevisionEngine::util::Random;
using RevisionEngine::util::Vec3D;

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

constexpr int WORLD_COORD_MIN = static_cast<int>(0xfe363c80);
constexpr int WORLD_COORD_MAX = 0x1c9c380;

} // namespace

bool NextTickEntryTreeOrder::operator()(const NextTickListEntry* a, const NextTickListEntry* b) const
{
    return a->comparer(*b) < 0;
}

std::size_t NextTickEntryPtrHash::operator()(const NextTickListEntry* entry) const
{
    return static_cast<std::size_t>(entry->hashCode());
}

bool NextTickEntryPtrEqual::operator()(const NextTickListEntry* a, const NextTickListEntry* b) const
{
    return a->equals(*b);
}

std::size_t ChunkCoordIntPairHash::operator()(const ChunkCoordIntPair& chunkcoordintpair) const
{
    return static_cast<std::size_t>(chunkcoordintpair.hashCode());
}

WorldChunkManager* World::getWorldChunkManager()
{
    return worldProvider->worldChunkMgr;
}

World::World(ISaveHandler* isavehandler, const std::string& s, WorldProvider* worldprovider, WorldSettings* worldsettings) : difficultySetting(0), worldProvider(worldprovider), findingSpawnPoint(false), DIST_HASH_MAGIC(0x3c6ef35f), prevRainingStrength(0.0f), rainingStrength(0.0f), prevThunderingStrength(0.0f), thunderingStrength(0.0f), lockTimestamp(currentTimeMillis()), saveHandler(isavehandler), spawnHostileMobs(true), spawnPeacefulMobs(true), allPlayersSleeping(false), scanningTileEntities(false), lightUpdateBlockList({})
{
    heightShift = 7;
    xShift = heightShift + 4;
    worldHeight = 1 << heightShift;
    worldMaxY = worldHeight - 1;
    seaLevel = worldHeight / 2 - 1;
    scheduledUpdatesAreImmediate = false;
    cloudColour = 0xffffffL;
    skylightSubtracted = 0;
    {
        Random random;
        updateLCG = random.nextInt();
    }
    lastLightningBolt = 0;
    lightningFlash = 0;
    editingBlocks = false;
    autosavePeriod = 50;
    rand = new Random();
    isNewWorld = false;
    soundCounter = rand->nextInt(12000);
    multiplayerWorld = false;
    worldInfo = new WorldInfo(*worldsettings, s);
    mapStorage = new MapStorage(isavehandler);
    worldprovider->registerWorld(this);
    chunkProvider = getChunkProvider();
    calculateInitialSkylight();
    calculateInitialWeather();
}

World::World(World* world, WorldProvider* worldprovider) : difficultySetting(0), worldProvider(worldprovider), findingSpawnPoint(false), DIST_HASH_MAGIC(0x3c6ef35f), prevRainingStrength(0.0f), rainingStrength(0.0f), prevThunderingStrength(0.0f), thunderingStrength(0.0f), lockTimestamp(world->lockTimestamp), saveHandler(world->saveHandler), spawnHostileMobs(true), spawnPeacefulMobs(true), allPlayersSleeping(false), scanningTileEntities(false), lightUpdateBlockList({})
{
    heightShift = 7;
    xShift = heightShift + 4;
    worldHeight = 1 << heightShift;
    worldMaxY = worldHeight - 1;
    seaLevel = worldHeight / 2 - 1;
    scheduledUpdatesAreImmediate = false;
    cloudColour = 0xffffffL;
    skylightSubtracted = 0;
    {
        Random random;
        updateLCG = random.nextInt();
    }
    lastLightningBolt = 0;
    lightningFlash = 0;
    editingBlocks = false;
    autosavePeriod = 50;
    rand = new Random();
    isNewWorld = false;
    soundCounter = rand->nextInt(12000);
    multiplayerWorld = false;
    worldInfo = new WorldInfo(*world->worldInfo);
    mapStorage = new MapStorage(saveHandler);
    worldprovider->registerWorld(this);
    chunkProvider = getChunkProvider();
    calculateInitialSkylight();
    calculateInitialWeather();
}

World::World(ISaveHandler* isavehandler, const std::string& s, WorldSettings* worldsettings) : World(isavehandler, s, worldsettings, nullptr)
{
}

World::World(ISaveHandler* isavehandler, const std::string& s, WorldSettings* worldsettings, WorldProvider* worldprovider) : difficultySetting(0), worldInfo(isavehandler->loadWorldInfo()), worldProvider(worldprovider != nullptr ? worldprovider : (worldInfo != nullptr && worldInfo->getDimension() != 0 ? WorldProvider::getProviderForDimension(worldInfo->getDimension()) : WorldProvider::getProviderForDimension(0))), findingSpawnPoint(false), DIST_HASH_MAGIC(0x3c6ef35f), prevRainingStrength(0.0f), rainingStrength(0.0f), prevThunderingStrength(0.0f), thunderingStrength(0.0f), lockTimestamp(currentTimeMillis()), saveHandler(isavehandler), spawnHostileMobs(true), spawnPeacefulMobs(true), allPlayersSleeping(false), scanningTileEntities(false), lightUpdateBlockList({})
{
    heightShift = 7;
    xShift = heightShift + 4;
    worldHeight = 1 << heightShift;
    worldMaxY = worldHeight - 1;
    seaLevel = worldHeight / 2 - 1;
    scheduledUpdatesAreImmediate = false;
    cloudColour = 0xffffffL;
    skylightSubtracted = 0;
    {
        Random random;
        updateLCG = random.nextInt();
    }
    lastLightningBolt = 0;
    lightningFlash = 0;
    editingBlocks = false;
    autosavePeriod = 50;
    rand = new Random();
    soundCounter = rand->nextInt(12000);
    multiplayerWorld = false;
    mapStorage = new MapStorage(isavehandler);
    isNewWorld = worldInfo == nullptr;
    bool flag = false;
    if (worldInfo == nullptr)
    {
        worldInfo = new WorldInfo(*worldsettings, s);
        flag = true;
    }
    else
    {
        worldInfo->setWorldName(s);
    }
    worldProvider->registerWorld(this);
    chunkProvider = getChunkProvider();
    if (flag)
    {
        getInitialSpawnLocation();
        // Bonus chest (1.5.2): only when creating a brand-new world with the
        // flag set — loading an existing save never regenerates it.
        if (worldsettings != nullptr && worldsettings->isBonusChestEnabled())
        {
            createBonusChest();
        }
        saveLevel();
    }
    calculateInitialSkylight();
    calculateInitialWeather();
}

void World::createBonusChest()
{
    static std::vector<WeightedRandomChestContent*> content = {
        new WeightedRandomChestContent(280, 0, 1, 3, 10),
        new WeightedRandomChestContent(5, 0, 1, 3, 10),
        new WeightedRandomChestContent(17, 0, 1, 3, 10),
        new WeightedRandomChestContent(275, 0, 1, 1, 3),
        new WeightedRandomChestContent(271, 0, 1, 1, 5),
        new WeightedRandomChestContent(274, 0, 1, 1, 3),
        new WeightedRandomChestContent(270, 0, 1, 1, 5),
        new WeightedRandomChestContent(260, 0, 2, 3, 5),
        new WeightedRandomChestContent(297, 0, 2, 3, 3),
    };

    WorldGeneratorBonusChest generator(content, 10);
    for (int attempt = 0; attempt < 10; attempt++)
    {
        const int x = worldInfo->getSpawnX() + rand->nextInt(6) - rand->nextInt(6);
        const int z = worldInfo->getSpawnZ() + rand->nextInt(6) - rand->nextInt(6);
        const int y = getTopSolidOrLiquidBlock(x, z) + 1;
        if (generator.generate(this, *rand, x, y, z))
        {
            break;
        }
    }
}

World::~World()
{
    SpawnerAnimals::onWorldUnloaded(this);
    delete chunkProvider;
    chunkProvider = nullptr;
    delete worldInfo;
    worldInfo = nullptr;
    delete mapStorage;
    mapStorage = nullptr;
    delete rand;
    rand = nullptr;
    delete worldProvider; // worldProvider is a const pointer (it is never replaced), so it can be freed but not nulled.

    for (NextTickListEntry* nextticklistentry : scheduledTickSet)
    {
        delete nextticklistentry;
    }

    for (TileEntity* tileentity : ownedTileEntities)
    {
        delete tileentity;
    }
    ownedTileEntities.clear();

    // Every non-player entity that was alive in this world belongs to it.
    // The client owns the local player (EntityPlayerSP), so players are skipped;
    // everything else (mobs, items, weather, queued deletions) would otherwise leak 
    // whenever a dimension or save is replaced, which is a lot of memory in console worlds.
    std::unordered_set<Entity*> freedEntities;
    auto freeEntity = [&freedEntities](Entity* entity)
    {
        if (entity == nullptr || dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            return;
        }
        if (!freedEntities.insert(entity).second)
        {
            return;
        }
        delete entity;
    };
    for (Entity* entity : loadedEntityList)
    {
        freeEntity(entity);
    }
    for (Entity* entity : unloadedEntityList)
    {
        freeEntity(entity);
    }
    for (Entity* entity : weatherEffects)
    {
        freeEntity(entity);
    }
    for (const PendingEntityDelete& pending : pendingEntityDeletions)
    {
        freeEntity(pending.entity);
    }
    loadedEntityList.clear();
    unloadedEntityList.clear();
    weatherEffects.clear();
    playerEntities.clear();
    pendingEntityDeletions.clear();
    pendingDeleteSet.clear();
}

IChunkProvider* World::getChunkProvider()
{
    IChunkLoader* ichunkloader = saveHandler->getChunkLoader(worldProvider);
    return new ChunkProvider(this, ichunkloader, worldProvider->getChunkProvider());
}

void World::getInitialSpawnLocation()
{
    if (!worldProvider->canRespawnHere())
    {
        worldInfo->setSpawn(0, worldProvider->func_46066_g(), 0);
        return;
    }
    findingSpawnPoint = true;
    const EnumWorldType worldType = worldInfo->func_46133_t();
    const bool finite = isFiniteWorld();
    const int spawnY = worldProvider->func_46066_g();

    if (worldType == EnumWorldType::BETA)
    {
        // b1.7.3 started at the origin and walked until the uncovered block was sand.
        // A finite map additionally has to keep that walk inside its generated bounds.
        int i = finite ? getWorldCenterBlock() : 0;
        int j = i;
        const int spawnMin = finite ? getWorldMinBlock() + 16 : 0;
        const int spawnMax = finite ? getWorldMaxBlock() - 16 : 0;
        auto clampBeta = [&](int& value)
        {
            if (!finite)
            {
                return;
            }
            if (value < spawnMin) value = spawnMin;
            else if (value >= spawnMax) value = spawnMax - 1;
        };
        clampBeta(i);
        clampBeta(j);
        for (int attempt = 0; attempt < 1000 && !worldProvider->canCoordinateBeSpawn(i, j); ++attempt)
        {
            i += rand->nextInt(64) - rand->nextInt(64);
            j += rand->nextInt(64) - rand->nextInt(64);
            clampBeta(i);
            clampBeta(j);
        }
        worldInfo->setSpawn(i, spawnY, j);
        findingSpawnPoint = false;
        return;
    }

    if (worldType == EnumWorldType::POCKET)
    {
        // Pocket started at block 128 and used a 32-block walk, accepting
        // the first top block that rendered solidly (not water or foliage).
        int i = finite ? getWorldCenterBlock() : 128;
        int j = i;
        const int spawnMin = finite ? getWorldMinBlock() + 4 : 4;
        const int spawnMax = finite ? getWorldMaxBlock() - 4 : 252;
        auto clampPocket = [&](int& value)
        {
            if (value < spawnMin) value = spawnMin;
            else if (value >= spawnMax) value = spawnMax - 1;
        };
        clampPocket(i);
        clampPocket(j);
        Random pocketRandom(1);
        for (int attempt = 0; attempt < 1000 && !worldProvider->canCoordinateBeSpawn(i, j); ++attempt)
        {
            i += pocketRandom.nextInt(32) - pocketRandom.nextInt(32);
            j += pocketRandom.nextInt(32) - pocketRandom.nextInt(32);
            clampPocket(i);
            clampPocket(j);
        }
        worldInfo->setSpawn(i, spawnY, j);
        findingSpawnPoint = false;
        return;
    }

    WorldChunkManager* worldchunkmanager = getWorldChunkManager();
    std::vector<BiomeGenBase*>& list = worldchunkmanager->getBiomesToSpawnIn();
    Random random(getWorldSeed());
    // Console maps search around the origin; pocket maps around block 128.
    ChunkPosition* chunkposition = worldchunkmanager->func_35556_a(getWorldCenterBlock(), getWorldCenterBlock(), 256, list, random);
    int i = 0;
    int j = worldProvider->func_46066_g();
    int k = 0;
    if (chunkposition != nullptr)
    {
        i = chunkposition->x;
        k = chunkposition->z;
    }
    else
    {
        std::printf("Unable to find spawn biome\n");
    }
    // Finite maps must spawn inside the generated area.
    // Console clamps its spawn search to the map bounds.
    const int spawnMin = getWorldMinBlock() + 16;
    const int spawnMax = getWorldMaxBlock() - 16;
    auto clampSpawn = [&](int& value)
    {
        if (!finite)
        {
            return;
        }
        if (value < spawnMin) value = spawnMin;
        else if (value >= spawnMax) value = spawnMax - 1;
    };
    clampSpawn(i);
    clampSpawn(k);
    int l = 0;
    do
    {
        if (worldProvider->canCoordinateBeSpawn(i, k))
        {
            break;
        }
        i += random.nextInt(64) - random.nextInt(64);
        k += random.nextInt(64) - random.nextInt(64);
        clampSpawn(i);
        clampSpawn(k);
    }
    while (++l != 1000);
    worldInfo->setSpawn(i, j, k);
    findingSpawnPoint = false;
}

ChunkCoordinates* World::getEntrancePortalLocation()
{
    return worldProvider->getEntrancePortalLocation();
}

void World::setSpawnLocation()
{
    if (worldInfo->getSpawnY() <= 0)
    {
        worldInfo->setSpawnY(worldHeight / 2);
    }
    int i = worldInfo->getSpawnX();
    int j = worldInfo->getSpawnZ();
    const bool finite = isFiniteWorld();
    const EnumWorldType worldType = worldInfo->func_46133_t();

    if (worldType == EnumWorldType::BETA)
    {
        const int spawnMin = finite ? getWorldMinBlock() + 16 : 0;
        const int spawnMax = finite ? getWorldMaxBlock() - 16 : 0;
        auto clampBeta = [&](int& value)
        {
            if (!finite)
            {
                return;
            }
            if (value < spawnMin) value = spawnMin;
            else if (value >= spawnMax) value = spawnMax - 1;
        };
        clampBeta(i);
        clampBeta(j);
        int k = 0;
        do
        {
            if (getFirstUncoveredBlock(i, j) != 0)
            {
                break;
            }
            i += rand->nextInt(8) - rand->nextInt(8);
            j += rand->nextInt(8) - rand->nextInt(8);
            clampBeta(i);
            clampBeta(j);
        }
        while (++k != 10000);
    }
    else if (worldType == EnumWorldType::POCKET)
    {
        const int spawnMin = finite ? getWorldMinBlock() + 4 : 4;
        const int spawnMax = finite ? getWorldMaxBlock() - 4 : 252;
        auto clampPocket = [&](int& value)
        {
            if (value < spawnMin) value = spawnMin;
            else if (value >= spawnMax) value = spawnMax - 1;
        };
        clampPocket(i);
        clampPocket(j);
        Random pocketRandom(1);
        int k = 0;
        do
        {
            if (worldProvider->canCoordinateBeSpawn(i, j))
            {
                break;
            }
            i += pocketRandom.nextInt(8) - pocketRandom.nextInt(8);
            j += pocketRandom.nextInt(8) - pocketRandom.nextInt(8);
            clampPocket(i);
            clampPocket(j);
        }
        while (++k != 10000);
    }
    else
    {
        const int spawnMin = getWorldMinBlock() + 16;
        const int spawnMax = getWorldMaxBlock() - 16;
        auto clampSpawn = [&](int& value)
        {
            if (!finite)
            {
                return;
            }
            if (value < spawnMin) value = spawnMin;
            else if (value >= spawnMax) value = spawnMax - 1;
        };
        clampSpawn(i);
        clampSpawn(j);
        int k = 0;
        do
        {
            if (getFirstUncoveredBlock(i, j) != 0)
            {
                break;
            }
            i += rand->nextInt(8) - rand->nextInt(8);
            j += rand->nextInt(8) - rand->nextInt(8);
            clampSpawn(i);
            clampSpawn(j);
        }
        while (++k != 10000);
    }
    worldInfo->setSpawnX(i);
    worldInfo->setSpawnZ(j);
}

int World::getFirstUncoveredBlock(int i, int j)
{
    int k;
    for (k = seaLevel; !isAirBlock(i, k + 1, j); k++)
    {
    }
    return getBlockId(i, k, j);
}

void World::emptyMethod1()
{
}

void World::spawnPlayerWithLoadedChunks(EntityPlayer* entityplayer)
{
    try
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound = worldInfo->getPlayerNBTTagCompound();
        if (nbttagcompound != nullptr)
        {
            entityplayer->readFromNBT(nbttagcompound);
            worldInfo->setPlayerNBTTagCompound(nullptr);
            for (int tries = 0; tries < 256 && entityplayer->posY < static_cast<double>(worldHeight); tries++)
            {
                entityplayer->setPosition(entityplayer->posX, entityplayer->posY, entityplayer->posZ);
                if (getCollidingBoundingBoxes(entityplayer, entityplayer->boundingBox).empty())
                {
                    break;
                }
                entityplayer->posY += 1.0;
            }
        }
        // Center the chunk provider on the spawning player's position.
        {
            ChunkProviderLoadOrGenerate* cp = dynamic_cast<ChunkProviderLoadOrGenerate*>(chunkProvider);
            if (cp != nullptr)
            {
                cp->setCurrentChunkOver(RevisionEngine::util::MathHelper::floor_double(entityplayer->posX) >> 4, RevisionEngine::util::MathHelper::floor_double(entityplayer->posZ) >> 4);
            }
        }
        spawnEntityInWorld(entityplayer);
    }
    catch (std::exception& exception)
    {
        std::fprintf(stderr, "%s\n", exception.what());
    }
}

void World::saveWorld(bool flag, IProgressUpdate* iprogressupdate)
{
    if (!chunkProvider->canSave())
    {
        return;
    }
    if (iprogressupdate != nullptr)
    {
        iprogressupdate->displaySavingString("Saving level");
    }
    saveLevel();
    if (iprogressupdate != nullptr)
    {
        iprogressupdate->displayLoadingString("Saving chunks");
    }
    chunkProvider->saveChunks(flag, iprogressupdate);
}

void World::saveLevel()
{
    checkSessionLock();
    saveHandler->saveWorldInfoAndPlayer(worldInfo, playerEntities);
    mapStorage->saveAllData();
}

bool World::quickSaveWorld(int i)
{
    if (!chunkProvider->canSave())
    {
        return true;
    }
    if (i == 0)
    {
        saveLevel();
    }
    return chunkProvider->saveChunks(false, nullptr);
}

int World::getBlockId(int i, int j, int k)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return 0;
    }
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldHeight)
    {
        return 0;
    }
    return getChunkFromChunkCoords(i >> 4, k >> 4)->getBlockID(i & 0xf, j, k & 0xf);
}

bool World::isAirBlock(int i, int j, int k)
{
    return getBlockId(i, j, k) == 0;
}

bool World::doesBlockHaveSolidTopSurface(int i, int j, int k)
{
    if (isBlockNormalCube(i, j, k))
    {
        return true;
    }
    const int id = getBlockId(i, j, k);
    return id != 0 && Block::blocksList[id] != nullptr && Block::blocksList[id]->blockMaterial == Material::ground;
}

bool World::blockExists(int i, int j, int k)
{
    if (j < 0 || j >= worldHeight)
    {
        return false;
    }
    return chunkExists(i >> 4, k >> 4);
}

bool World::doChunksNearChunkExist(int i, int j, int k, int l)
{
    return checkChunksExist(i - l, j - l, k - l, i + l, j + l, k + l);
}

bool World::checkChunksExist(int i, int j, int k, int l, int i1, int j1)
{
    if (i1 < 0 || j >= worldHeight)
    {
        return false;
    }
    i >>= 4;
    j >>= 4;
    k >>= 4;
    l >>= 4;
    i1 >>= 4;
    j1 >>= 4;
    const bool finite = isFiniteWorld();
    for (int k1 = i; k1 <= l; k1++)
    {
        for (int l1 = k; l1 <= j1; l1++)
        {
            if (finite && !isWithinWorldChunkBounds(k1, l1))
            {
                continue;
            }
            if (!chunkExists(k1, l1))
            {
                return false;
            }
        }
    }
    return true;
}

bool World::isChunkLoaded(int i, int j)
{
    if (!chunkExists(i, j))
    {
        return false;
    }
    Chunk* chunk = chunkProvider->provideChunk(i, j);
    return chunk != nullptr && dynamic_cast<EmptyChunk*>(chunk) == nullptr;
}

bool World::chunkExists(int i, int j)
{
    return chunkProvider->chunkExists(i, j);
}

Chunk* World::getChunkFromBlockCoords(int i, int j)
{
    return getChunkFromChunkCoords(i >> 4, j >> 4);
}

Chunk* World::getChunkFromChunkCoords(int i, int j)
{
    return chunkProvider->provideChunk(i, j);
}

bool World::setBlockAndMetadata(int i, int j, int k, int l, int i1)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return false;
    }
    // The edge of a finite world is sealed: nothing may be built beyond
    // the map bounds. The console illusion ring is still simulated normally
    // (ice forming or melting, water spreading, pistons pushing into it);
    // only the player's ability to target it is restricted, in the ray trace.
    if (!isWithinWorldBounds(i, k))
    {
        return false;
    }
    if (j < 0)
    {
        return false;
    }
    if (j >= worldHeight)
    {
        return false;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    bool flag = chunk->setBlockIDWithMetadata(i & 0xf, j, k & 0xf, l, i1);
    updateAllLightTypes(i, j, k);
    return flag;
}

bool World::setBlock(int i, int j, int k, int l)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return false;
    }
    // Same rule as setBlockAndMetadata: the illusion ring takes part in
    // world simulation, it is only off limits to the player's crosshair.
    if (!isWithinWorldBounds(i, k))
    {
        return false;
    }
    if (j < 0)
    {
        return false;
    }
    if (j >= worldHeight)
    {
        return false;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    bool flag = chunk->setBlockID(i & 0xf, j, k & 0xf, l);
    updateAllLightTypes(i, j, k);
    return flag;
}

Material* World::getBlockMaterial(int i, int j, int k)
{
    int l = getBlockId(i, j, k);
    if (l <= 0 || l >= static_cast<int>(Block::blocksList.size()))
    {
        return Material::air;
    }
    // A save written by another platform (or a newer content set) can hold a
    // block id this build never registered: blocksList[l] is then null and
    // dereferencing it killed the whole process while a chunk populated.
    Block* block = Block::blocksList[static_cast<std::size_t>(l)];
    return block != nullptr ? block->blockMaterial : Material::air;
}

bool World::isLiquidBlock(int i, int j, int k)
{
    Material* material = getBlockMaterial(i, j, k);
    return material != nullptr && material->getIsLiquid();
}

int World::getBlockMetadata(int i, int j, int k)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return 0;
    }
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldHeight)
    {
        return 0;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    i &= 0xf;
    k &= 0xf;
    return chunk->getBlockMetadata(i, j, k);
}

void World::setBlockMetadataWithNotify(int i, int j, int k, int l)
{
    if (setBlockMetadata(i, j, k, l))
    {
        int i1 = getBlockId(i, j, k);
        if (Block::requiresSelfNotify[i1 & 0xff])
        {
            notifyBlockChange(i, j, k, i1);
        }
        else
        {
            notifyBlocksOfNeighborChange(i, j, k, i1);
        }
    }
}

bool World::setBlockMetadata(int i, int j, int k, int l)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return false;
    }
    if (!isWithinWorldBounds(i, k))
    {
        return false;
    }
    if (j < 0)
    {
        return false;
    }
    if (j >= worldHeight)
    {
        return false;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    i &= 0xf;
    k &= 0xf;
    return chunk->setBlockMetadata(i, j, k, l);
}

bool World::setBlockWithNotify(int i, int j, int k, int l)
{
    if (setBlock(i, j, k, l))
    {
        notifyBlockChange(i, j, k, l);
        return true;
    }
    return false;
}

bool World::setBlockAndMetadataWithNotify(int i, int j, int k, int l, int i1)
{
    if (setBlockAndMetadata(i, j, k, l, i1))
    {
        notifyBlockChange(i, j, k, l);
        return true;
    }
    return false;
}

void World::markBlockNeedsUpdate(int i, int j, int k)
{
    for (int l = 0; l < static_cast<int>(worldAccesses.size()); l++)
    {
        worldAccesses[l]->markBlockAndNeighborsNeedsUpdate(i, j, k);
    }
}

void World::notifyBlockChange(int i, int j, int k, int l)
{
    markBlockNeedsUpdate(i, j, k);
    notifyBlocksOfNeighborChange(i, j, k, l);
}

void World::markBlocksDirtyVertical(int i, int j, int k, int l)
{
    if (k > l)
    {
        int i1 = l;
        l = k;
        k = i1;
    }
    if (!worldProvider->hasNoSky)
    {
        for (int j1 = k; j1 <= l; j1++)
        {
            updateLightByType(EnumSkyBlock::Sky, i, j1, j);
        }
    }
    markBlocksDirty(i, k, j, i, l, j);
}

void World::markBlockAsNeedsUpdate(int i, int j, int k)
{
    for (int l = 0; l < static_cast<int>(worldAccesses.size()); l++)
    {
        worldAccesses[l]->markBlockRangeNeedsUpdate(i, j, k, i, j, k);
    }
}

void World::markBlocksDirty(int i, int j, int k, int l, int i1, int j1)
{
    for (int k1 = 0; k1 < static_cast<int>(worldAccesses.size()); k1++)
    {
        worldAccesses[k1]->markBlockRangeNeedsUpdate(i, j, k, l, i1, j1);
    }
}

void World::notifyBlocksOfNeighborChange(int i, int j, int k, int l)
{
    notifyBlockOfNeighborChange(i - 1, j, k, l);
    notifyBlockOfNeighborChange(i + 1, j, k, l);
    notifyBlockOfNeighborChange(i, j - 1, k, l);
    notifyBlockOfNeighborChange(i, j + 1, k, l);
    notifyBlockOfNeighborChange(i, j, k - 1, l);
    notifyBlockOfNeighborChange(i, j, k + 1, l);
}

void World::notifyBlockOfNeighborChange(int i, int j, int k, int l)
{
    if (editingBlocks || multiplayerWorld)
    {
        return;
    }
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block != nullptr)
    {
        block->onNeighborBlockChange(this, i, j, k, l);
    }
}

bool World::canBlockSeeTheSky(int i, int j, int k)
{
    return getChunkFromChunkCoords(i >> 4, k >> 4)->canBlockSeeTheSky(i & 0xf, j, k & 0xf);
}

int World::getFullBlockLightValue(int i, int j, int k)
{
    // Block light beyond the border is not part of the finite world.
    if (isFiniteWorld() && !isWithinWorldBounds(i, k))
    {
        return 0;
    }
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldHeight)
    {
        j = worldHeight - 1;
    }
    if (!chunkExists(i >> 4, k >> 4))
    {
        return 0;
    }
    return getChunkFromChunkCoords(i >> 4, k >> 4)->getBlockLightValue(i & 0xf, j, k & 0xf, 0);
}

int World::getBlockLightValue(int i, int j, int k)
{
    return getBlockLightValue_do(i, j, k, true);
}

int World::getBlockLightValue_do(int i, int j, int k, bool flag)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return 15;
    }
    if (flag)
    {
        int l = getBlockId(i, j, k);
        if (l == Block::stairSingle->blockID || l == Block::tilledField->blockID || l == Block::stairCompactCobblestone->blockID || l == Block::stairCompactPlanks->blockID || l == Block::stairsWoodSpruce->blockID || l == Block::stairsWoodBirch->blockID)
        {
            int i1 = getBlockLightValue_do(i, j + 1, k, false);
            int j1 = getBlockLightValue_do(i + 1, j, k, false);
            int k1 = getBlockLightValue_do(i - 1, j, k, false);
            int l1 = getBlockLightValue_do(i, j, k + 1, false);
            int i2 = getBlockLightValue_do(i, j, k - 1, false);
            if (j1 > i1)
            {
                i1 = j1;
            }
            if (k1 > i1)
            {
                i1 = k1;
            }
            if (l1 > i1)
            {
                i1 = l1;
            }
            if (i2 > i1)
            {
                i1 = i2;
            }
            return i1;
        }
    }
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldHeight)
    {
        j = worldHeight - 1;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    i &= 0xf;
    k &= 0xf;
    return chunk->getBlockLightValue(i, j, k, skylightSubtracted);
}

int World::getHeightValue(int i, int j)
{
    if (i < WORLD_COORD_MIN || j < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || j >= WORLD_COORD_MAX)
    {
        return 0;
    }
    if (!chunkExists(i >> 4, j >> 4))
    {
        return 0;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, j >> 4);
    return chunk->getHeightValue(i & 0xf, j & 0xf);
}

int World::getSkyBlockTypeBrightness(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    if (worldProvider->hasNoSky && enumskyblock == EnumSkyBlock::Sky)
    {
        return 0;
    }
    // The continuation terrain past a finite map's border is only a picture:
    // light sources out there do not exist and must not illuminate the map.
    if (enumskyblock == EnumSkyBlock::Block && isFiniteWorld() && !isWithinWorldBounds(i, k))
    {
        return 0;
    }
    if (j < 0)
    {
        j = 0;
    }
    if (j >= worldHeight && enumskyblock == EnumSkyBlock::Sky)
    {
        return 15;
    }
    if (j < 0 || j >= worldHeight || i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return enumSkyBlockDefaultLightValue(enumskyblock);
    }
    int l = i >> 4;
    int i1 = k >> 4;
    if (!chunkExists(l, i1))
    {
        return 0;
    }
    if (Block::useNeighborBrightness[getBlockId(i, j, k)])
    {
        int j1 = getSavedLightValue(enumskyblock, i, j + 1, k);
        int k1 = getSavedLightValue(enumskyblock, i + 1, j, k);
        int l1 = getSavedLightValue(enumskyblock, i - 1, j, k);
        int i2 = getSavedLightValue(enumskyblock, i, j, k + 1);
        int j2 = getSavedLightValue(enumskyblock, i, j, k - 1);
        if (k1 > j1)
        {
            j1 = k1;
        }
        if (l1 > j1)
        {
            j1 = l1;
        }
        if (i2 > j1)
        {
            j1 = i2;
        }
        if (j2 > j1)
        {
            j1 = j2;
        }
        return j1;
    }
    Chunk* chunk = getChunkFromChunkCoords(l, i1);
    return chunk->getSavedLightValue(enumskyblock, i & 0xf, j, k & 0xf);
}

int World::getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    if (enumskyblock == EnumSkyBlock::Block && isFiniteWorld() && !isWithinWorldBounds(i, k))
    {
        return 0;
    }
    if (j < 0)
    {
        j = 0;
    }
    if (j >= worldHeight)
    {
        j = worldHeight - 1;
    }
    if (j < 0 || j >= worldHeight || i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return enumSkyBlockDefaultLightValue(enumskyblock);
    }
    int l = i >> 4;
    int i1 = k >> 4;
    if (!chunkExists(l, i1))
    {
        return 0;
    }
    Chunk* chunk = getChunkFromChunkCoords(l, i1);
    return chunk->getSavedLightValue(enumskyblock, i & 0xf, j, k & 0xf);
}

void World::setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l)
{
    // Finite maps have no simulated lighting beyond their border; the void
    // discards light there, so writing it only dirties render chunks.
    if (isFiniteWorld() && !isWithinWorldBounds(i, k))
    {
        return;
    }
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return;
    }
    if (j < 0)
    {
        return;
    }
    if (j >= worldHeight)
    {
        return;
    }
    if (!chunkExists(i >> 4, k >> 4))
    {
        return;
    }
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    chunk->setLightValue(enumskyblock, i & 0xf, j, k & 0xf, l);
    for (int i1 = 0; i1 < static_cast<int>(worldAccesses.size()); i1++)
    {
        worldAccesses[i1]->markBlockAndNeighborsNeedsUpdate(i, j, k);
    }
}

int World::getLightBrightnessForSkyBlocks(int i, int j, int k, int l)
{
    int i1 = getSkyBlockTypeBrightness(EnumSkyBlock::Sky, i, j, k);
    int j1 = getSkyBlockTypeBrightness(EnumSkyBlock::Block, i, j, k);
    if (j1 < l)
    {
        j1 = l;
    }
    return i1 << 20 | j1 << 4;
}

float World::getBrightness(int i, int j, int k, int l)
{
    int i1 = getBlockLightValue(i, j, k);
    if (i1 < l)
    {
        i1 = l;
    }
    return worldProvider->lightBrightnessTable[i1];
}

float World::getLightBrightness(int i, int j, int k)
{
    return worldProvider->lightBrightnessTable[getBlockLightValue(i, j, k)];
}

bool World::isDaytime()
{
    return skylightSubtracted < 4;
}

bool World::isNightMode() const
{
    return nightMode;
}

void World::setNightMode(bool flag)
{
    nightMode = flag;
}

MovingObjectPosition* World::rayTraceBlocks(Vec3D* vec3d, Vec3D* vec3d1)
{
    return rayTraceBlocks_do_do(vec3d, vec3d1, false, false);
}

MovingObjectPosition* World::rayTraceBlocks(Vec3D* vec3d, Vec3D* vec3d1, bool hitOutsideBounds)
{
    return rayTraceBlocks_do_do(vec3d, vec3d1, false, false, false, hitOutsideBounds);
}

MovingObjectPosition* World::rayTraceBlocks_do(Vec3D* vec3d, Vec3D* vec3d1, bool flag)
{
    return rayTraceBlocks_do_do(vec3d, vec3d1, flag, false);
}

MovingObjectPosition* World::rayTraceBlocksForPlayer(Vec3D* vec3d, Vec3D* vec3d1)
{
    return rayTraceBlocksForPlayer(vec3d, vec3d1, false);
}

MovingObjectPosition* World::rayTraceBlocksForPlayer(Vec3D* vec3d, Vec3D* vec3d1, bool includeLiquid)
{
    MovingObjectPosition* hit = rayTraceBlocks_do_do(vec3d, vec3d1, includeLiquid, false, true);
    if (hit == nullptr || hit->typeOfHit != util::MovingObjectType::Tile ||
        !isFiniteWorld() || worldInfo == nullptr ||
        worldInfo->getWorldSize() != EnumWorldSize::CONSOLE)
    {
        return hit;
    }
    // Console: the outermost ring of the map  is not selectable at all, 
    // and the ring's inward neighbours cannot be selected through the side face that points at the border.
    const int minSelectable = getWorldMinBlock() + 1;
    const int maxSelectable = getWorldMaxBlock() - 2;
    int x = hit->blockX;
    int z = hit->blockZ;
    switch (hit->sideHit)
    {
        case 4: // WEST (-X)
            if (x < 0) x -= 1;
            break;
        case 5: // EAST (+X)
            if (x > 0) x += 1;
            break;
        case 2: // NORTH (-Z)
            if (z < 0) z -= 1;
            break;
        case 3: // SOUTH (+Z)
            if (z > 0) z += 1;
            break;
        default:
            break;
    }
    if (x < minSelectable || x > maxSelectable || z < minSelectable || z > maxSelectable)
    {
        delete hit;
        return nullptr;
    }
    return hit;
}

MovingObjectPosition* World::rayTraceBlocks_do_do(Vec3D* vec3d, Vec3D* vec3d1, bool flag, bool flag1, bool skipIllusion, bool hitOutsideBounds)
{
    if (std::isnan(vec3d->xCoord) || std::isnan(vec3d->yCoord) || std::isnan(vec3d->zCoord))
    {
        return nullptr;
    }
    if (std::isnan(vec3d1->xCoord) || std::isnan(vec3d1->yCoord) || std::isnan(vec3d1->zCoord))
    {
        return nullptr;
    }
    int i = MathHelper::floor_double(vec3d1->xCoord);
    int j = MathHelper::floor_double(vec3d1->yCoord);
    int k = MathHelper::floor_double(vec3d1->zCoord);
    int l = MathHelper::floor_double(vec3d->xCoord);
    int i1 = MathHelper::floor_double(vec3d->yCoord);
    int j1 = MathHelper::floor_double(vec3d->zCoord);
    const bool finite = isFiniteWorld();
    const auto rayIgnoresBlock = [this, finite, skipIllusion, hitOutsideBounds](int x, int z)
    {
        if (finite && !isWithinWorldBounds(x, z))
        {
            // The continuation chunks past a finite map's border are drawn, not played.
            // Splash potions, ender pearls and experience bottles opt out and fly through.
            return !hitOutsideBounds;
        }
        return finite && skipIllusion && isIllusionBlock(x, z);
    };
    if (!rayIgnoresBlock(l, j1))
    {
        int k1 = getBlockId(l, i1, j1);
        int i2 = getBlockMetadata(l, i1, j1);
        Block* block = Block::blocksList[k1];
        if ((!flag1 || block == nullptr || block->getCollisionBoundingBoxFromPool(this, l, i1, j1) != nullptr) && k1 > 0 && block->canCollideCheck(i2, flag))
        {
            MovingObjectPosition* movingobjectposition = block->collisionRayTrace(this, l, i1, j1, vec3d, vec3d1);
            if (movingobjectposition != nullptr)
            {
                return movingobjectposition;
            }
        }
    }
    for (int l1 = 200; l1-- >= 0;)
    {
        if (std::isnan(vec3d->xCoord) || std::isnan(vec3d->yCoord) || std::isnan(vec3d->zCoord))
        {
            return nullptr;
        }
        if (l == i && i1 == j && j1 == k)
        {
            return nullptr;
        }
        bool flag2 = true;
        bool flag3 = true;
        bool flag4 = true;
        double d = 999.0;
        double d1 = 999.0;
        double d2 = 999.0;
        if (i > l)
        {
            d = (double)l + 1.0;
        }
        else if (i < l)
        {
            d = (double)l + 0.0;
        }
        else
        {
            flag2 = false;
        }
        if (j > i1)
        {
            d1 = (double)i1 + 1.0;
        }
        else if (j < i1)
        {
            d1 = (double)i1 + 0.0;
        }
        else
        {
            flag3 = false;
        }
        if (k > j1)
        {
            d2 = (double)j1 + 1.0;
        }
        else if (k < j1)
        {
            d2 = (double)j1 + 0.0;
        }
        else
        {
            flag4 = false;
        }
        double d3 = 999.0;
        double d4 = 999.0;
        double d5 = 999.0;
        double d6 = vec3d1->xCoord - vec3d->xCoord;
        double d7 = vec3d1->yCoord - vec3d->yCoord;
        double d8 = vec3d1->zCoord - vec3d->zCoord;
        if (flag2)
        {
            d3 = (d - vec3d->xCoord) / d6;
        }
        if (flag3)
        {
            d4 = (d1 - vec3d->yCoord) / d7;
        }
        if (flag4)
        {
            d5 = (d2 - vec3d->zCoord) / d8;
        }
        std::int8_t byte0 = 0;
        if (d3 < d4 && d3 < d5)
        {
            if (i > l)
            {
                byte0 = 4;
            }
            else
            {
                byte0 = 5;
            }
            vec3d->xCoord = d;
            vec3d->yCoord += d7 * d3;
            vec3d->zCoord += d8 * d3;
        }
        else if (d4 < d5)
        {
            if (j > i1)
            {
                byte0 = 0;
            }
            else
            {
                byte0 = 1;
            }
            vec3d->xCoord += d6 * d4;
            vec3d->yCoord = d1;
            vec3d->zCoord += d8 * d4;
        }
        else
        {
            if (k > j1)
            {
                byte0 = 2;
            }
            else
            {
                byte0 = 3;
            }
            vec3d->xCoord += d6 * d5;
            vec3d->yCoord += d7 * d5;
            vec3d->zCoord = d2;
        }
        Vec3D* vec3d2 = Vec3D::createVector(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord);
        l = (int)(vec3d2->xCoord = MathHelper::floor_double(vec3d->xCoord));
        if (byte0 == 5)
        {
            l--;
            vec3d2->xCoord++;
        }
        i1 = (int)(vec3d2->yCoord = MathHelper::floor_double(vec3d->yCoord));
        if (byte0 == 1)
        {
            i1--;
            vec3d2->yCoord++;
        }
        j1 = (int)(vec3d2->zCoord = MathHelper::floor_double(vec3d->zCoord));
        if (byte0 == 3)
        {
            j1--;
            vec3d2->zCoord++;
        }
        if (rayIgnoresBlock(l, j1))
        {
            continue;
        }
        int j2 = getBlockId(l, i1, j1);
        int k2 = getBlockMetadata(l, i1, j1);
        Block* block1 = Block::blocksList[j2];
        if ((!flag1 || block1 == nullptr || block1->getCollisionBoundingBoxFromPool(this, l, i1, j1) != nullptr) && j2 > 0 && block1->canCollideCheck(k2, flag))
        {
            MovingObjectPosition* movingobjectposition1 = block1->collisionRayTrace(this, l, i1, j1, vec3d, vec3d1);
            if (movingobjectposition1 != nullptr)
            {
                return movingobjectposition1;
            }
        }
    }
    return nullptr;
}

void World::playSoundAtEntity(Entity* entity, const std::string& s, float f, float f1)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->playSound(s, entity->posX, entity->posY - (double)entity->yOffset, entity->posZ, f, f1);
    }
}

void World::playSoundEffect(double d, double d1, double d2, const std::string& s, float f, float f1)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->playSound(s, d, d1, d2, f, f1);
    }
}

void World::playRecord(const std::string& s, const std::string& displayName, int i, int j, int k)
{
    for (int l = 0; l < static_cast<int>(worldAccesses.size()); l++)
    {
        worldAccesses[l]->playRecord(s, displayName, i, j, k);
    }
}

void World::spawnParticle(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->spawnParticle(s, d, d1, d2, d3, d4, d5);
    }
}

void World::spawnFootprint(double d, double d1, double d2, float yaw, float alpha)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->spawnFootprint(d, d1, d2, yaw, alpha);
    }
}

bool World::addWeatherEffect(Entity* entity)
{
    weatherEffects.push_back(entity);
    return true;
}

bool World::spawnEntityInWorld(Entity* entity)
{
    if (entity == nullptr)
    {
        return false;
    }
    if (isBetaWorldFeature() && dynamic_cast<EntityPlayer*>(entity) == nullptr && dynamic_cast<EntityFishHook*>(entity) == nullptr && !BetaContent::isAllowedEntityName(entity->getEntityString()))
    {
        return false;
    }
    if (isPocketWorldFeature() && dynamic_cast<EntityPlayer*>(entity) == nullptr && !PocketContent::isAllowedEntityName(entity->getEntityString()))
    {
        return false;
    }
    int i = MathHelper::floor_double(entity->posX / 16.0);
    int j = MathHelper::floor_double(entity->posZ / 16.0);
    bool flag = false;
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        flag = true;
    }
    if (flag || chunkExists(i, j))
    {
        if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(entity);
            playerEntities.push_back(entityplayer);
            updateAllPlayersSleepingFlag();
        }
        getChunkFromChunkCoords(i, j)->addEntity(entity);
        loadedEntityList.push_back(entity);
        obtainEntitySkin(entity);
        return true;
    }
    return false;
}

void World::obtainEntitySkin(Entity* entity)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->obtainEntitySkin(entity);
    }
}

void World::releaseEntitySkin(Entity* entity)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->releaseEntitySkin(entity);
    }
}

void World::setEntityDead(Entity* entity)
{
    if (entity->riddenByEntity != nullptr)
    {
        entity->riddenByEntity->mountEntity(nullptr);
    }
    if (entity->ridingEntity != nullptr)
    {
        entity->mountEntity(nullptr);
    }
    entity->setEntityDead();
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        playerEntities.erase(std::remove(playerEntities.begin(), playerEntities.end(), dynamic_cast<EntityPlayer*>(entity)), playerEntities.end());
        updateAllPlayersSleepingFlag();
    }
}

void World::addWorldAccess(IWorldAccess* iworldaccess)
{
    worldAccesses.push_back(iworldaccess);
}

void World::removeWorldAccess(IWorldAccess* iworldaccess)
{
    worldAccesses.erase(std::remove(worldAccesses.begin(), worldAccesses.end(), iworldaccess), worldAccesses.end());
}

std::vector<AxisAlignedBB*>& World::getCollidingBoundingBoxes(Entity* entity, AxisAlignedBB* axisalignedbb)
{
    collidingBoundingBoxes.clear();
    const bool validBox = std::isfinite(axisalignedbb->minX) && std::isfinite(axisalignedbb->minY) && std::isfinite(axisalignedbb->minZ) && std::isfinite(axisalignedbb->maxX) && std::isfinite(axisalignedbb->maxY) && std::isfinite(axisalignedbb->maxZ);
    int i = 0;
    int j = 0;
    int k = 0;
    int l = 0;
    int i1 = 0;
    int j1 = 0;
    if (validBox)
    {
        i = MathHelper::floor_double(axisalignedbb->minX);
        j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
        k = MathHelper::floor_double(axisalignedbb->minY);
        l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
        i1 = MathHelper::floor_double(axisalignedbb->minZ);
        j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    }
    // Console/pocket editions seal the map with an invisible wall.
    const bool finite = isFiniteWorld();
    const int worldMin = getWorldMinBlock();
    const int worldMax = getWorldMaxBlock();
    for (int k1 = i; validBox && k1 < j; k1++)
    {
        for (int l1 = i1; l1 < j1; l1++)
        {
            if (finite && (k1 < worldMin || k1 >= worldMax || l1 < worldMin || l1 >= worldMax))
            {
                // Outside the map every block position is treated as rock (stone).
                const int borderYMin = std::max(k - 1, -1);
                const int borderYMax = worldInfo->getWorldSize() == EnumWorldSize::POCKET ? std::min(l, worldHeight) : l;
                for (int i2 = borderYMin; i2 < borderYMax; i2++)
                {
                    collidingBoundingBoxes.push_back(AxisAlignedBB::getBoundingBoxFromPool(k1, i2, l1, k1 + 1, i2 + 1, l1 + 1));
                }
                continue;
            }
            if (!blockExists(k1, worldHeight / 2, l1))
            {
                continue;
            }
            // One chunk lookup per block column instead of one per sampled
            // block; entity movement calls this once per axis per tick, so
            // this removes thousands of redundant provideChunk dispatches.
            Chunk* chunk = getChunkFromChunkCoords(k1 >> 4, l1 >> 4);
            if (chunk == nullptr || chunk->isEmpty())
            {
                continue;
            }
            for (int i2 = k - 1; i2 < l; i2++)
            {
                if (i2 < 0 || i2 >= worldHeight)
                {
                    continue;
                }
                Block* block = Block::blocksList[chunk->getBlockID(k1 & 0xf, i2, l1 & 0xf)];
                if (block != nullptr)
                {
                    block->getCollidingBoundingBoxes(this, k1, i2, l1, axisalignedbb, collidingBoundingBoxes);
                }
            }
        }
    }
    const bool finiteVoidSeal = hasWorldFloor();
    if (validBox && finiteVoidSeal && (k - 1) < 0)
    {
        const int bottom = std::max(k - 1, -64);
        for (int k1 = i; k1 < j; k1++)
        {
            for (int l1 = i1; l1 < j1; l1++)
            {
                collidingBoundingBoxes.push_back(AxisAlignedBB::getBoundingBoxFromPool(k1, bottom, l1, k1 + 1, 0, l1 + 1));
            }
        }
    }
    double d = 0.25;
    std::vector<Entity*>& list = getEntitiesWithinAABBExcludingEntity(entity, axisalignedbb->expand(d, d, d));
    for (int j2 = 0; j2 < static_cast<int>(list.size()); j2++)
    {
        AxisAlignedBB* axisalignedbb1 = list[j2]->getBoundingBox();
        if (axisalignedbb1 != nullptr && axisalignedbb1->intersectsWith(*axisalignedbb))
        {
            collidingBoundingBoxes.push_back(axisalignedbb1);
        }
        axisalignedbb1 = entity->getCollisionBox(list[j2]);
        if (axisalignedbb1 != nullptr && axisalignedbb1->intersectsWith(*axisalignedbb))
        {
            collidingBoundingBoxes.push_back(axisalignedbb1);
        }
    }
    return collidingBoundingBoxes;
}

int World::calculateSkylightSubtracted(float f)
{
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket saturates at 0.8 (level 8)
        // rather than stepping all the way to eleven.
        const float f1 = getCelestialAngle(f);
        float f2 = 1.0f - (MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.5f);
        if (f2 < 0.0f)
        {
            f2 = 0.0f;
        }
        if (f2 > 0.8f)
        {
            f2 = 0.8f;
        }
        return static_cast<int>(f2 * 11.0f);
    }
    float f1 = getCelestialAngle(f);
    float f2 = 1.0f - (MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.5f);
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    f2 = 1.0f - f2;
    f2 = (float)((double)f2 * (1.0 - (double)(getRainStrength(f) * 5.0f) / 16.0));
    f2 = (float)((double)f2 * (1.0 - (double)(getWeightedThunderStrength(f) * 5.0f) / 16.0));
    f2 = 1.0f - f2;
    return (int)(f2 * 11.0f);
}

float World::func_35464_b(float f)
{
    float f1 = getCelestialAngle(f);
    float f2 = 1.0f - (MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.2f);
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    f2 = 1.0f - f2;
    f2 = (float)((double)f2 * (1.0 - (double)(getRainStrength(f) * 5.0f) / 16.0));
    f2 = (float)((double)f2 * (1.0 - (double)(getWeightedThunderStrength(f) * 5.0f) / 16.0));
    return f2 * 0.8f + 0.2f;
}

Vec3D* World::getSkyColor(Entity* entity, float f)
{
    float f1 = getCelestialAngle(f);
    float f2 = MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.5f;
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket uses one fixed sky colour. Keep Pocket's 0.75 daylight
        // cap and do not apply Java's rain or thunder blending.
        if (f2 > 0.75f)
        {
            f2 = 0.75f;
        }
        return Vec3D::createVector((0x30 / 255.0f) * f2, (0x70 / 255.0f) * f2, (0xff / 255.0f) * f2);
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    int i = MathHelper::floor_double(entity->posX);
    int j = MathHelper::floor_double(entity->posZ);
    // Beta samples raw climate temperature here; its sky colours are not
    // the 1.1 height-adjusted biome colours.
    float f3 = getWorldChunkManager()->getTemperature(i, 64, j);
    int k = getWorldChunkManager()->getBiomeGenAt(i, j)->getSkyColorByTemp(f3);
    float f4 = (float)(k >> 16 & 0xff) / 255.0f;
    float f5 = (float)(k >> 8 & 0xff) / 255.0f;
    float f6 = (float)(k & 0xff) / 255.0f;
    f4 *= f2;
    f5 *= f2;
    f6 *= f2;
    float f7 = getRainStrength(f);
    if (f7 > 0.0f)
    {
        float f8 = (f4 * 0.3f + f5 * 0.59f + f6 * 0.11f) * 0.6f;
        float f10 = 1.0f - f7 * 0.75f;
        f4 = f4 * f10 + f8 * (1.0f - f10);
        f5 = f5 * f10 + f8 * (1.0f - f10);
        f6 = f6 * f10 + f8 * (1.0f - f10);
    }
    float f9 = getWeightedThunderStrength(f);
    if (f9 > 0.0f)
    {
        float f11 = (f4 * 0.3f + f5 * 0.59f + f6 * 0.11f) * 0.2f;
        float f13 = 1.0f - f9 * 0.75f;
        f4 = f4 * f13 + f11 * (1.0f - f13);
        f5 = f5 * f13 + f11 * (1.0f - f13);
        f6 = f6 * f13 + f11 * (1.0f - f13);
    }
    if (lightningFlash > 0)
    {
        float f12 = (float)lightningFlash - f;
        if (f12 > 1.0f)
        {
            f12 = 1.0f;
        }
        f12 *= 0.45f;
        f4 = f4 * (1.0f - f12) + 0.8f * f12;
        f5 = f5 * (1.0f - f12) + 0.8f * f12;
        f6 = f6 * (1.0f - f12) + 1.0f * f12;
    }
    return Vec3D::createVector(f4, f5, f6);
}

float World::getCelestialAngle(float f)
{
    return worldProvider->calculateCelestialAngle(worldInfo->getWorldTime(), f);
}

int World::func_40475_d(float f)
{
    return worldProvider->func_40470_b(worldInfo->getWorldTime(), f);
}

float World::getCelestialAngleRadians(float f)
{
    float f1 = getCelestialAngle(f);
    return f1 * 3.141593f * 2.0f;
}

Vec3D* World::drawClouds(float f)
{
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket Edition's clouds were plain white, with no biome tint and
        // no rain or thunder blending, dimmed only by the day cycle.
        const float f1 = getCelestialAngle(f);
        float f2 = MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.5f;
        if (f2 < 0.0f)
        {
            f2 = 0.0f;
        }
        if (f2 > 1.0f)
        {
            f2 = 1.0f;
        }
        return Vec3D::createVector(f2 * 0.9f + 0.1f, f2 * 0.9f + 0.1f, f2 * 0.85f + 0.15f);
    }
    float f1 = getCelestialAngle(f);
    float f2 = MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + 0.5f;
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    float f3 = (float)(cloudColour >> 16 & 255L) / 255.0f;
    float f4 = (float)(cloudColour >> 8 & 255L) / 255.0f;
    float f5 = (float)(cloudColour & 255L) / 255.0f;
    float f6 = getRainStrength(f);
    if (f6 > 0.0f)
    {
        float f7 = (f3 * 0.3f + f4 * 0.59f + f5 * 0.11f) * 0.6f;
        float f9 = 1.0f - f6 * 0.95f;
        f3 = f3 * f9 + f7 * (1.0f - f9);
        f4 = f4 * f9 + f7 * (1.0f - f9);
        f5 = f5 * f9 + f7 * (1.0f - f9);
    }
    f3 *= f2 * 0.9f + 0.1f;
    f4 *= f2 * 0.9f + 0.1f;
    f5 *= f2 * 0.85f + 0.15f;
    float f8 = getWeightedThunderStrength(f);
    if (f8 > 0.0f)
    {
        float f10 = (f3 * 0.3f + f4 * 0.59f + f5 * 0.11f) * 0.2f;
        float f11 = 1.0f - f8 * 0.95f;
        f3 = f3 * f11 + f10 * (1.0f - f11);
        f4 = f4 * f11 + f10 * (1.0f - f11);
        f5 = f5 * f11 + f10 * (1.0f - f11);
    }
    return Vec3D::createVector(f3, f4, f5);
}

Vec3D* World::getFogColor(float f)
{
    float f1 = getCelestialAngle(f);
    Vec3D vec3d = worldProvider->getFogColor(f1, f);
    return Vec3D::createVector(vec3d.xCoord, vec3d.yCoord, vec3d.zCoord);
}

int World::getPrecipitationHeight(int i, int j)
{
    return getChunkFromBlockCoords(i, j)->getPrecipitationHeight(i & 0xf, j & 0xf);
}

int World::getTopSolidOrLiquidBlock(int i, int j)
{
    Chunk* chunk = getChunkFromBlockCoords(i, j);
    int k = worldHeight - 1;
    i &= 0xf;
    j &= 0xf;
    while (k > 0)
    {
        int l = chunk->getBlockID(i, k, j);
        if (l == 0 || Block::blocksList[l] == nullptr)
        {
            k--;
            continue;
        }

        // Java 1.1 skips liquids and leaves and stops at the first solid, non-leaf block.
        Material* material = Block::blocksList[l]->blockMaterial;
        if (!material->getIsSolid() || material == Material::leaves)
        {
            k--;
            continue;
        }
        return k + 1;
    }
    return -1;
}

float World::getStarBrightness(float f)
{
    float f1 = getCelestialAngle(f);
    // Beta used 0.75 where Java uses 0.25, so its stars stay
    // hidden longer around sunrise and fade in later at dusk.
    float f2 = 1.0f - (MathHelper::cos(f1 * 3.141593f * 2.0f) * 2.0f + (util::EnvironmentMode::isBeta() ? 0.75f : 0.25f));
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    return f2 * f2 * 0.5f;
}

void World::scheduleBlockUpdate(int i, int j, int k, int l, int i1)
{
    // Own the entry until it is actually inserted: an immediate update,
    // an out-of-range block and a duplicate schedule must not leak it.
    std::unique_ptr<NextTickListEntry> nextticklistentry = std::make_unique<NextTickListEntry>(i, j, k, l);
    std::int8_t byte0 = 8;
    if (scheduledUpdatesAreImmediate)
    {
        if (checkChunksExist(nextticklistentry->xCoord - byte0, nextticklistentry->yCoord - byte0, nextticklistentry->zCoord - byte0, nextticklistentry->xCoord + byte0, nextticklistentry->yCoord + byte0, nextticklistentry->zCoord + byte0))
        {
            int j1 = getBlockId(nextticklistentry->xCoord, nextticklistentry->yCoord, nextticklistentry->zCoord);
            if (j1 == nextticklistentry->blockID && j1 > 0)
            {
                Block::blocksList[j1]->updateTick(this, nextticklistentry->xCoord, nextticklistentry->yCoord, nextticklistentry->zCoord, *rand);
            }
        }
        return;
    }
    if (checkChunksExist(i - byte0, j - byte0, k - byte0, i + byte0, j + byte0, k + byte0))
    {
        if (l > 0)
        {
            nextticklistentry->setScheduledTime((std::int64_t)i1 + worldInfo->getWorldTime());
        }
        NextTickListEntry* entry = nextticklistentry.get();
        if (!scheduledTickSet.contains(entry))
        {
            scheduledTickSet.insert(nextticklistentry.release());
            scheduledTickTreeSet.insert(entry);
        }
    }
}

void World::func_41083_e(int i, int j, int k, int l, int i1)
{
    std::unique_ptr<NextTickListEntry> nextticklistentry = std::make_unique<NextTickListEntry>(i, j, k, l);
    if (l > 0)
    {
        nextticklistentry->setScheduledTime((std::int64_t)i1 + worldInfo->getWorldTime());
    }
    NextTickListEntry* entry = nextticklistentry.get();
    if (!scheduledTickSet.contains(entry))
    {
        scheduledTickSet.insert(nextticklistentry.release());
        scheduledTickTreeSet.insert(entry);
    }
}

void World::updateEntities()
{
    util::AxisAlignedBB::clearBoundingBoxPool();
    sweepPendingEntityDeletions();
    Profiler::startSection("entities");
    for (EntityPlayer* player : playerEntities)
    {
        if (player == nullptr || player->isDead)
        {
            continue;
        }
        if (std::find(loadedEntityList.begin(), loadedEntityList.end(), player) == loadedEntityList.end())
        {
            loadedEntityList.push_back(player);
            obtainEntitySkin(player);
            if (!player->addedToChunk)
            {
                updateEntityWithOptionalForce(player, true);
            }
        }
    }
    Profiler::startSection("global");
    if (tickingEnabled)
    {
        for (int i = 0; i < static_cast<int>(weatherEffects.size()); i++)
        {
            Entity* entity = weatherEffects[i];
            entity->onUpdate();
        }
    }
    weatherEffects.erase(std::remove_if(weatherEffects.begin(), weatherEffects.end(), [this](Entity* e)
    {
        if (e->isDead)
        {
            scheduleEntityDeletion(e);
            return true;
        }
        return false;
    }),
    weatherEffects.end());
    Profiler::endStartSection("remove");
    if (!unloadedEntityList.empty())
    {
        std::unordered_set<Entity*> unloadSet(unloadedEntityList.begin(), unloadedEntityList.end());
        std::vector<Entity*> kept;
        kept.reserve(loadedEntityList.size());
        for (Entity* e : loadedEntityList)
        {
            if (unloadSet.find(e) == unloadSet.end())
            {
                kept.push_back(e);
            }
        }
        loadedEntityList.swap(kept);
    }
    for (int j = 0; j < static_cast<int>(unloadedEntityList.size()); j++)
    {
        Entity* entity1 = unloadedEntityList[j];
        int i1 = entity1->chunkCoordX;
        int k1 = entity1->chunkCoordZ;
        if (entity1->addedToChunk && chunkExists(i1, k1))
        {
            getChunkFromChunkCoords(i1, k1)->removeEntity(entity1);
        }
    }
    for (int k = 0; k < static_cast<int>(unloadedEntityList.size()); k++)
    {
        releaseEntitySkin(unloadedEntityList[k]);
        // Only a dead entity is reclaimed; a live one stays parked in its
        // chunk's entity bucket and returns on the next onChunkLoad (Java
        // keeps chunk entities alive for the chunk's lifetime).
        if (unloadedEntityList[k]->isDead)
        {
            scheduleEntityDeletion(unloadedEntityList[k]);
        }
    }
    unloadedEntityList.clear();
    Profiler::endStartSection("regular");
    for (int l = 0; l < static_cast<int>(loadedEntityList.size()); l++)
    {
        Entity* entity2 = loadedEntityList[l];
        if (entity2->ridingEntity != nullptr)
        {
            if (!entity2->ridingEntity->isDead && entity2->ridingEntity->riddenByEntity == entity2)
            {
                continue;
            }
            entity2->ridingEntity->riddenByEntity = nullptr;
            entity2->ridingEntity = nullptr;
        }
        if (!entity2->isDead)
        {
            // /tick off: only players (and whatever a player is riding) still
            // tick, so movement and interaction stay live while mobs freeze.
            const bool isPlayer = dynamic_cast<EntityPlayer*>(entity2) != nullptr;
            const bool riddenByPlayer = entity2->riddenByEntity != nullptr && dynamic_cast<EntityPlayer*>(entity2->riddenByEntity) != nullptr;
            if (tickingEnabled || isPlayer || riddenByPlayer)
            {
                updateEntity(entity2);
            }
        }
        Profiler::startSection("remove");
        if (entity2->isDead)
        {
            int j1 = entity2->chunkCoordX;
            int l1 = entity2->chunkCoordZ;
            if (entity2->addedToChunk && chunkExists(j1, l1))
            {
                getChunkFromChunkCoords(j1, l1)->removeEntity(entity2);
            }
            releaseEntitySkin(entity2);
        }
        Profiler::endSection();
    }
    // Single compaction pass: erasing per dying entity was an O(n) vector
    // shift, making mob-kill / item-pile frames O(n^2). Built-in removal also
    // catches entities killed during another entity's update. Dead entities
    // go to the reclamation list (freed after a grace period) instead of
    // being dropped on the floor.
    {
        std::vector<Entity*> kept;
        kept.reserve(loadedEntityList.size());
        for (Entity* e : loadedEntityList)
        {
            if (e->isDead)
            {
                scheduleEntityDeletion(e);
            }
            else
            {
                kept.push_back(e);
            }
        }
        loadedEntityList.swap(kept);
    }
    Profiler::endStartSection("tileEntities");
    scanningTileEntities = true;
    auto tileIt = loadedTileEntityList.begin();
    while (tileIt != loadedTileEntityList.end())
    {
        TileEntity* tileentity = *tileIt;
        if (tickingEnabled && !tileentity->isInvalid() && tileentity->worldObj != nullptr && blockExists(tileentity->xCoord, tileentity->yCoord, tileentity->zCoord))
        {
            tileentity->updateEntity();
        }
        if (tileentity->isInvalid())
        {
            tileIt = loadedTileEntityList.erase(tileIt);
            if (chunkExists(tileentity->xCoord >> 4, tileentity->zCoord >> 4))
            {
                Chunk* chunk = getChunkFromChunkCoords(tileentity->xCoord >> 4, tileentity->zCoord >> 4);
                if (chunk != nullptr)
                {
                    chunk->removeChunkBlockTileEntity(tileentity->xCoord & 0xf, tileentity->yCoord, tileentity->zCoord & 0xf);
                }
            }
        }
        else
        {
            ++tileIt;
        }
    }
    scanningTileEntities = false;
    if (!entityRemoval.empty())
    {
        for (TileEntity* tileentity : entityRemoval)
        {
            loadedTileEntityList.erase(std::remove(loadedTileEntityList.begin(), loadedTileEntityList.end(), tileentity), loadedTileEntityList.end());
        }
        entityRemoval.clear();
    }
    Profiler::endStartSection("pendingTileEntities");
    if (!addedTileEntityList.empty())
    {
        for (TileEntity* tileentity1 : addedTileEntityList)
        {
            if (!tileentity1->isInvalid())
            {
                if (std::find(loadedTileEntityList.begin(), loadedTileEntityList.end(), tileentity1) == loadedTileEntityList.end())
                {
                    loadedTileEntityList.push_back(tileentity1);
                }
                registerTileEntity(tileentity1);
                if (chunkExists(tileentity1->xCoord >> 4, tileentity1->zCoord >> 4))
                {
                    Chunk* chunk1 = getChunkFromChunkCoords(tileentity1->xCoord >> 4, tileentity1->zCoord >> 4);
                    if (chunk1 != nullptr)
                    {
                        chunk1->setChunkBlockTileEntity(tileentity1->xCoord & 0xf, tileentity1->yCoord, tileentity1->zCoord & 0xf, tileentity1);
                    }
                }
                markBlockNeedsUpdate(tileentity1->xCoord, tileentity1->yCoord, tileentity1->zCoord);
            }
        }
        addedTileEntityList.clear();
    }
    Profiler::endSection();
    Profiler::endSection();
}

void World::addTileEntity(const std::vector<TileEntity*>& collection)
{
    for (TileEntity* tileentity : collection)
    {
        registerTileEntity(tileentity);
    }
    if (scanningTileEntities)
    {
        addedTileEntityList.insert(addedTileEntityList.end(), collection.begin(), collection.end());
    }
    else
    {
        loadedTileEntityList.insert(loadedTileEntityList.end(), collection.begin(), collection.end());
    }
}

void World::updateEntity(Entity* entity)
{
    updateEntityWithOptionalForce(entity, true);
}

void World::updateEntityWithOptionalForce(Entity* entity, bool flag)
{
    int i = MathHelper::floor_double(entity->posX);
    int j = MathHelper::floor_double(entity->posZ);
    std::int8_t byte0 = 32;
    if (flag && !checkChunksExist(i - byte0, 0, j - byte0, i + byte0, worldHeight, j + byte0))
    {
        return;
    }
    entity->lastTickPosX = entity->posX;
    entity->lastTickPosY = entity->posY;
    entity->lastTickPosZ = entity->posZ;
    entity->prevRotationYaw = entity->rotationYaw;
    entity->prevRotationPitch = entity->rotationPitch;
    if (flag && entity->addedToChunk)
    {
        if (entity->ridingEntity != nullptr)
        {
            entity->updateRidden();
        }
        else
        {
            entity->onUpdate();
        }
    }
    Profiler::startSection("chunkCheck");
    if (std::isnan(entity->posX) || std::isinf(entity->posX))
    {
        entity->posX = entity->lastTickPosX;
    }
    if (std::isnan(entity->posY) || std::isinf(entity->posY))
    {
        entity->posY = entity->lastTickPosY;
    }
    if (std::isnan(entity->posZ) || std::isinf(entity->posZ))
    {
        entity->posZ = entity->lastTickPosZ;
    }
    if (std::isnan(entity->rotationPitch) || std::isinf(entity->rotationPitch))
    {
        entity->rotationPitch = entity->prevRotationPitch;
    }
    if (std::isnan(entity->rotationYaw) || std::isinf(entity->rotationYaw))
    {
        entity->rotationYaw = entity->prevRotationYaw;
    }
    if (std::isnan(entity->motionX) || std::isinf(entity->motionX))
    {
        entity->motionX = 0.0;
    }
    if (std::isnan(entity->motionY) || std::isinf(entity->motionY))
    {
        entity->motionY = 0.0;
    }
    if (std::isnan(entity->motionZ) || std::isinf(entity->motionZ))
    {
        entity->motionZ = 0.0;
    }
    int k = MathHelper::floor_double(entity->posX / 16.0);
    int l = MathHelper::floor_double(entity->posY / 16.0);
    int i1 = MathHelper::floor_double(entity->posZ / 16.0);
    if (!entity->addedToChunk || entity->chunkCoordX != k || entity->chunkCoordY != l || entity->chunkCoordZ != i1)
    {
        if (entity->addedToChunk && chunkExists(entity->chunkCoordX, entity->chunkCoordZ))
        {
            getChunkFromChunkCoords(entity->chunkCoordX, entity->chunkCoordZ)->removeEntityAtIndex(entity, entity->chunkCoordY);
        }
        if (chunkExists(k, i1))
        {
            entity->addedToChunk = true;
            getChunkFromChunkCoords(k, i1)->addEntity(entity);
        }
        else
        {
            entity->addedToChunk = false;
        }
    }
    Profiler::endSection();
    if (flag && entity->addedToChunk && entity->riddenByEntity != nullptr)
    {
        if (entity->riddenByEntity->isDead || entity->riddenByEntity->ridingEntity != entity)
        {
            entity->riddenByEntity->ridingEntity = nullptr;
            entity->riddenByEntity = nullptr;
        }
        else
        {
            updateEntity(entity->riddenByEntity);
        }
    }
}

bool World::checkIfAABBIsClear(AxisAlignedBB* axisalignedbb)
{
    std::vector<Entity*>& list = getEntitiesWithinAABBExcludingEntity(nullptr, axisalignedbb);
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        Entity* entity = list[i];
        if (!entity->isDead && entity->preventEntitySpawning)
        {
            return false;
        }
    }
    return true;
}

bool World::getIsAnyLiquid(AxisAlignedBB* axisalignedbb)
{
    int i = MathHelper::floor_double(axisalignedbb->minX);
    int j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
    int k = MathHelper::floor_double(axisalignedbb->minY);
    int l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
    int i1 = MathHelper::floor_double(axisalignedbb->minZ);
    int j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    if (axisalignedbb->minX < 0.0)
    {
        i--;
    }
    if (axisalignedbb->minY < 0.0)
    {
        k--;
    }
    if (axisalignedbb->minZ < 0.0)
    {
        i1--;
    }
    for (int k1 = i; k1 < j; k1++)
    {
        for (int i2 = i1; i2 < j1; i2++)
        {
            if (!chunkExists(k1 >> 4, i2 >> 4))
            {
                continue;
            }
            Chunk* chunk = getChunkFromChunkCoords(k1 >> 4, i2 >> 4);
            if (chunk == nullptr || chunk->isEmpty())
            {
                continue;
            }
            for (int l1 = k; l1 < l; l1++)
            {
                if (l1 < 0 || l1 >= worldHeight)
                {
                    continue;
                }
                Block* block = Block::blocksList[chunk->getBlockID(k1 & 0xf, l1, i2 & 0xf)];
                if (block != nullptr && block->blockMaterial->getIsLiquid())
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool World::isBoundingBoxBurning(AxisAlignedBB* axisalignedbb)
{
    int i = MathHelper::floor_double(axisalignedbb->minX);
    int j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
    int k = MathHelper::floor_double(axisalignedbb->minY);
    int l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
    int i1 = MathHelper::floor_double(axisalignedbb->minZ);
    int j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    if (checkChunksExist(i, k, i1, j, l, j1))
    {
        for (int k1 = i; k1 < j; k1++)
        {
            for (int l1 = k; l1 < l; l1++)
            {
                for (int i2 = i1; i2 < j1; i2++)
                {
                    int j2 = getBlockId(k1, l1, i2);
                    if (j2 == Block::fire->blockID || j2 == Block::lavaMoving->blockID || j2 == Block::lavaStill->blockID)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool World::handleMaterialAcceleration(AxisAlignedBB* axisalignedbb, Material* material, Entity* entity)
{
    int i = MathHelper::floor_double(axisalignedbb->minX);
    int j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
    int k = MathHelper::floor_double(axisalignedbb->minY);
    int l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
    int i1 = MathHelper::floor_double(axisalignedbb->minZ);
    int j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    if (!checkChunksExist(i, k, i1, j, l, j1))
    {
        return false;
    }
    bool flag = false;
    Vec3D* vec3d = Vec3D::createVector(0.0, 0.0, 0.0);
    for (int k1 = i; k1 < j; k1++)
    {
        for (int l1 = k; l1 < l; l1++)
        {
            for (int i2 = i1; i2 < j1; i2++)
            {
                Block* block = Block::blocksList[getBlockId(k1, l1, i2)];
                if (block == nullptr || block->blockMaterial != material)
                {
                    continue;
                }
                double d1 = (float)(l1 + 1) - BlockFluid::getFluidHeightPercent(getBlockMetadata(k1, l1, i2));
                if ((double)l >= d1)
                {
                    flag = true;
                    block->velocityToAddToEntity(this, k1, l1, i2, entity, vec3d);
                }
            }
        }
    }
    if (vec3d->lengthVector() > 0.0)
    {
        vec3d = vec3d->normalize();
        double d = 0.014;
        entity->motionX += vec3d->xCoord * d;
        entity->motionY += vec3d->yCoord * d;
        entity->motionZ += vec3d->zCoord * d;
    }
    return flag;
}

bool World::isMaterialInBB(AxisAlignedBB* axisalignedbb, Material* material)
{
    int i = MathHelper::floor_double(axisalignedbb->minX);
    int j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
    int k = MathHelper::floor_double(axisalignedbb->minY);
    int l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
    int i1 = MathHelper::floor_double(axisalignedbb->minZ);
    int j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    for (int k1 = i; k1 < j; k1++)
    {
        for (int l1 = k; l1 < l; l1++)
        {
            for (int i2 = i1; i2 < j1; i2++)
            {
                Block* block = Block::blocksList[getBlockId(k1, l1, i2)];
                if (block != nullptr && block->blockMaterial == material)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool World::isAABBInMaterial(AxisAlignedBB* axisalignedbb, Material* material)
{
    int i = MathHelper::floor_double(axisalignedbb->minX);
    int j = MathHelper::floor_double(axisalignedbb->maxX + 1.0);
    int k = MathHelper::floor_double(axisalignedbb->minY);
    int l = MathHelper::floor_double(axisalignedbb->maxY + 1.0);
    int i1 = MathHelper::floor_double(axisalignedbb->minZ);
    int j1 = MathHelper::floor_double(axisalignedbb->maxZ + 1.0);
    for (int k1 = i; k1 < j; k1++)
    {
        for (int l1 = k; l1 < l; l1++)
        {
            for (int i2 = i1; i2 < j1; i2++)
            {
                Block* block = Block::blocksList[getBlockId(k1, l1, i2)];
                if (block == nullptr || block->blockMaterial != material)
                {
                    continue;
                }
                int j2 = getBlockMetadata(k1, l1, i2);
                double d = l1 + 1;
                if (j2 < 8)
                {
                    d = (double)(l1 + 1) - (double)j2 / 8.0;
                }
                if (d >= axisalignedbb->minY)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

float World::func_675_a(Vec3D* vec3d, AxisAlignedBB* axisalignedbb)
{
    double d = 1.0 / ((axisalignedbb->maxX - axisalignedbb->minX) * 2.0 + 1.0);
    double d1 = 1.0 / ((axisalignedbb->maxY - axisalignedbb->minY) * 2.0 + 1.0);
    double d2 = 1.0 / ((axisalignedbb->maxZ - axisalignedbb->minZ) * 2.0 + 1.0);
    int i = 0;
    int j = 0;
    for (float f = 0.0f; f <= 1.0f; f = (float)((double)f + d))
    {
        for (float f1 = 0.0f; f1 <= 1.0f; f1 = (float)((double)f1 + d1))
        {
            for (float f2 = 0.0f; f2 <= 1.0f; f2 = (float)((double)f2 + d2))
            {
                double d3 = axisalignedbb->minX + (axisalignedbb->maxX - axisalignedbb->minX) * (double)f;
                double d4 = axisalignedbb->minY + (axisalignedbb->maxY - axisalignedbb->minY) * (double)f1;
                double d5 = axisalignedbb->minZ + (axisalignedbb->maxZ - axisalignedbb->minZ) * (double)f2;
                if (rayTraceBlocks(Vec3D::createVector(d3, d4, d5), vec3d) == nullptr)
                {
                    i++;
                }
                j++;
            }
        }
    }
    return (float)i / (float)j;
}

void World::onBlockHit(EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    if (l == 0)
    {
        j--;
    }
    if (l == 1)
    {
        j++;
    }
    if (l == 2)
    {
        k--;
    }
    if (l == 3)
    {
        k++;
    }
    if (l == 4)
    {
        i--;
    }
    if (l == 5)
    {
        i++;
    }
    if (getBlockId(i, j, k) == Block::fire->blockID)
    {
        playAuxSFXAtEntity(entityplayer, 1004, i, j, k, 0);
        setBlockWithNotify(i, j, k, 0);
    }
}

std::string World::getDebugLoadedEntities()
{
    return std::string("All: ") + std::to_string(loadedEntityList.size());
}

std::string World::func_21119_g()
{
    return chunkProvider->makeString();
}

TileEntity* World::getBlockTileEntity(int i, int j, int k)
{
    Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
    if (chunk == nullptr)
    {
        return nullptr;
    }
    TileEntity* tileentity = chunk->getChunkBlockTileEntity(i & 0xf, j, k & 0xf);
    if (tileentity != nullptr)
    {
        return tileentity;
    }
    for (TileEntity* tileentity1 : addedTileEntityList)
    {
        if (!tileentity1->isInvalid() && tileentity1->xCoord == i && tileentity1->yCoord == j && tileentity1->zCoord == k)
        {
            return tileentity1;
        }
    }
    return nullptr;
}

void World::setBlockTileEntity(int i, int j, int k, TileEntity* tileentity)
{
    if (tileentity != nullptr && !tileentity->isInvalid())
    {
        registerTileEntity(tileentity);
        if (scanningTileEntities)
        {
            tileentity->xCoord = i;
            tileentity->yCoord = j;
            tileentity->zCoord = k;
            addedTileEntityList.push_back(tileentity);
        }
        else
        {
            loadedTileEntityList.push_back(tileentity);
            Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
            if (chunk != nullptr)
            {
                chunk->setChunkBlockTileEntity(i & 0xf, j, k & 0xf, tileentity);
            }
        }
    }
}

void World::removeBlockTileEntity(int i, int j, int k)
{
    TileEntity* tileentity = getBlockTileEntity(i, j, k);
    if (tileentity != nullptr && scanningTileEntities)
    {
        tileentity->invalidate();
        addedTileEntityList.erase(std::remove(addedTileEntityList.begin(), addedTileEntityList.end(), tileentity), addedTileEntityList.end());
    }
    else
    {
        if (tileentity != nullptr)
        {
            addedTileEntityList.erase(std::remove(addedTileEntityList.begin(), addedTileEntityList.end(), tileentity), addedTileEntityList.end());
            loadedTileEntityList.erase(std::remove(loadedTileEntityList.begin(), loadedTileEntityList.end(), tileentity), loadedTileEntityList.end());
        }
        Chunk* chunk = getChunkFromChunkCoords(i >> 4, k >> 4);
        if (chunk != nullptr)
        {
            chunk->removeChunkBlockTileEntity(i & 0xf, j, k & 0xf);
        }
    }
}

void World::markEntityForDespawn(TileEntity* tileentity)
{
    entityRemoval.push_back(tileentity);
}

void World::registerTileEntity(TileEntity* tileentity)
{
    if (tileentity != nullptr)
    {
        ownedTileEntities.insert(tileentity);
    }
}

void World::scheduleEntityDeletion(Entity* entity)
{
    if (entity == nullptr)
    {
        return;
    }

    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        return;
    }

    if (!pendingDeleteSet.insert(entity).second)
    {
        return;
    }
    pendingEntityDeletions.push_back(PendingEntityDelete{entity, tickCounter});

    if (chunkExists(entity->chunkCoordX, entity->chunkCoordZ))
    {
        Chunk* chunk = getChunkFromChunkCoords(entity->chunkCoordX, entity->chunkCoordZ);
        if (chunk != nullptr)
        {
            chunk->removeEntity(entity);
        }
    }
}

void World::sweepPendingEntityDeletions()
{
    tickCounter++;
    if (pendingEntityDeletions.empty())
    {
        return;
    }
    const int graceTicks = 120;
    auto it = std::remove_if(pendingEntityDeletions.begin(), pendingEntityDeletions.end(), [this, graceTicks](const PendingEntityDelete& pending)
    {
        if (tickCounter - pending.tick < graceTicks)
        {
            return false;
        }
        Entity* entity = pending.entity;
        loadedEntityList.erase(std::remove(loadedEntityList.begin(), loadedEntityList.end(), entity), loadedEntityList.end());
        weatherEffects.erase(std::remove(weatherEffects.begin(), weatherEffects.end(), entity), weatherEffects.end());
        unloadedEntityList.erase(std::remove(unloadedEntityList.begin(), unloadedEntityList.end(), entity), unloadedEntityList.end());
        if (chunkExists(entity->chunkCoordX, entity->chunkCoordZ))
        {
            Chunk* chunk = getChunkFromChunkCoords(entity->chunkCoordX, entity->chunkCoordZ);
            if (chunk != nullptr)
            {
                chunk->removeEntity(entity);
            }
        }
        if (entity->riddenByEntity != nullptr)
        {
            entity->riddenByEntity->mountEntity(nullptr);
        }
        if (entity->ridingEntity != nullptr)
        {
            entity->mountEntity(nullptr);
        }
        EntityPlayer* player = dynamic_cast<EntityPlayer*>(entity);
        if (player != nullptr)
        {
            playerEntities.erase(std::remove(playerEntities.begin(), playerEntities.end(), player), playerEntities.end());
            updateAllPlayersSleepingFlag();
        }
        delete entity;
        pendingDeleteSet.erase(entity);
        return true;
    });
    pendingEntityDeletions.erase(it, pendingEntityDeletions.end());
}

bool World::isBlockOpaqueCube(int i, int j, int k)
{
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block == nullptr)
    {
        return false;
    }
    return block->isOpaqueCube();
}

bool World::isBlockNormalCube(int i, int j, int k)
{
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block == nullptr)
    {
        return false;
    }
    return block->blockMaterial->getIsOpaque() && block->renderAsNormalBlock();
}

bool World::func_41082_b(int i, int j, int k, bool flag)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k >= WORLD_COORD_MAX)
    {
        return flag;
    }
    Chunk* chunk = chunkProvider->provideChunk(i >> 4, k >> 4);
    if (chunk == nullptr || chunk->isEmpty())
    {
        return flag;
    }
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block == nullptr)
    {
        return false;
    }
    return block->blockMaterial->getIsOpaque() && block->renderAsNormalBlock();
}

void World::saveWorldIndirectly(IProgressUpdate* iprogressupdate)
{
    saveWorld(true, iprogressupdate);
    try
    {
        ThreadedFileIOBase::threadedIOInstance().waitForFinish();
    }
    catch (std::exception& exception)
    {
        std::fprintf(stderr, "%s\n", exception.what());
    }
    REV11_LOG_DEBUG("World save completed\n");
}

void World::calculateInitialSkylight()
{
    int i = calculateSkylightSubtracted(1.0f);
    if (i != skylightSubtracted)
    {
        skylightSubtracted = i;
    }
}

void World::setAllowedMobSpawns(bool flag, bool flag1)
{
    spawnHostileMobs = flag;
    spawnPeacefulMobs = flag1;
}

void World::tick()
{
    if (getWorldInfo()->isHardcoreModeEnabled() && difficultySetting < 3)
    {
        difficultySetting = 3;
    }
    getWorldChunkManager()->cleanupCache();
    // /tick off: keep chunks around the moving player alive, but stop weather,
    // mob spawning, the daylight clock, scheduled block updates and random block ticks.
    // Player movement/interaction lives in updateEntities().
    if (!tickingEnabled)
    {
        chunkProvider->unload100OldestChunks();
        return;
    }
    updateWeather();
    if (isAllPlayersFullyAsleep())
    {
        // Beta 1.7.3 nightmares: a monster can find its way to the bed and
        // wake the player instead of the night being skipped.
        bool somebodyWokeUp = false;
        if (BetaContent::isBetaWorld(this) && spawnHostileMobs && difficultySetting >= 1)
        {
            somebodyWokeUp = SpawnerAnimals::attackSleepingPlayers(this);
        }
        if (!somebodyWokeUp)
        {
            const std::int64_t dayLength = worldProvider->getDayLength();
            std::int64_t l = worldInfo->getWorldTime() + dayLength;
            worldInfo->setWorldTime(l - l % dayLength);
            wakeUpAllPlayers();
        }
    }
    Profiler::startSection("mobSpawner");
    // Have the cave-less Sky Islands use Pocket's surface spawner
    // so its monsters keep the same density.
    const bool betaSkyIslandSpawner = worldProvider != nullptr && worldProvider->worldType == 1 && worldInfo->func_46133_t() == EnumWorldType::BETA;
    // The overworld spawner follows the world feature, not the terrain generator.
    // A Default feature therefore keeps the Default mob set even
    // when the terrain was generated by the Beta or Pocket generator.
    EnumWorldType spawnerType = EnumWorldType::DEFAULT;
    if (betaSkyIslandSpawner)
    {
        spawnerType = EnumWorldType::POCKET;
    }
    else if (worldInfo->getDimension() == 0)
    {
        switch (worldInfo->getWorldFeature())
        {
        case EnumWorldFeature::BETA:
            spawnerType = EnumWorldType::BETA;
            break;
        case EnumWorldFeature::POCKET:
            spawnerType = EnumWorldType::POCKET;
            break;
        default:
            spawnerType = EnumWorldType::DEFAULT;
            break;
        }
    }
    switch (spawnerType)
    {
    case EnumWorldType::BETA:
        SpawnerAnimals::performBetaSpawning(this, spawnHostileMobs, spawnPeacefulMobs);
        break;
    case EnumWorldType::POCKET:
        // Pocket attempts a spawn every two ticks. Friendly mobs are only
        // eligible in the two-tick window at the start of each 400-tick cycle,
        // which deliberately leaves the surface full of monsters despite the
        // generator having no cave spawn locations.
        SpawnerAnimals::performPocketSpawning(this, spawnHostileMobs, spawnPeacefulMobs && worldInfo->getWorldTime() % 400L < 2L);
        break;
    default:
        SpawnerAnimals::performSpawning(this, spawnHostileMobs, spawnPeacefulMobs && worldInfo->getWorldTime() % 400L == 0L);
        break;
    }
    if (betaSkyIslandSpawner)
    {
        // This is custom.
        SpawnerAnimals::performBetaEndGiantSpawning(this, spawnHostileMobs);
    }
    Profiler::endStartSection("chunkSource");
    chunkProvider->unload100OldestChunks();
    int i = calculateSkylightSubtracted(1.0f);
    if (i != skylightSubtracted)
    {
        skylightSubtracted = i;
        // Beta rebuilt every loaded chunk when the sky subtraction stepped;
        // its (and Pocket's) terrain colours are baked into the display lists.
        if (util::EnvironmentMode::usesLegacyLighting())
        {
            for (IWorldAccess* iworldaccess : worldAccesses)
            {
                iworldaccess->updateAllRenderers();
            }
        }
    }
    // A running nether reactor quickly advances the clock toward midnight.
    if (nightMode)
    {
        const std::int64_t now = worldInfo->getWorldTime();
        // Midnight is three quarters through the provider's day, which is
        // 18000 of 24000 on Java/Beta clocks and 14400 of Pocket's 19200.
        const std::int64_t midnight = static_cast<std::int64_t>(worldProvider->getDayLength()) * 3L / 4L;
        const std::int64_t dayTime = now % static_cast<std::int64_t>(worldProvider->getDayLength());
        if (dayTime != midnight)
        {
            std::int64_t target = now + 20L;
            if (dayTime < midnight && dayTime + 20L > midnight)
            {
                target = now - dayTime + midnight;
            }
            worldInfo->setWorldTime(target);
        }
    }
    // /gamerule doDaylightCycle=false freezes the day/night clock (1.5.2).
    else if (worldInfo->getGameRules()->getGameRuleBooleanValue("doDaylightCycle"))
    {
        std::int64_t l1 = worldInfo->getWorldTime() + 1L;
        worldInfo->setWorldTime(l1);
    }
    // Pocket's storage ticks on its own timer saves every 50th tick.
    // Keeping the timer independent of the world clock also stops
    // a frozen daylight cycle from saving every tick when the clock
    // happens to sit on a multiple of the period.
    saveTimer++;
    if (saveTimer >= autosavePeriod && !canNotSave)
    {
        saveTimer = 0;
        Profiler::endStartSection("save");
        saveWorld(false, nullptr);
    }
    Profiler::endStartSection("tickPending");
    tickUpdates(false);
    Profiler::endStartSection("tickTiles");
    updateBlocksAndPlayCaveSounds();
    Profiler::endSection();
}

void World::calculateInitialWeather()
{
    if (!worldProvider->hasWeather() || isPocketWorldFeature())
    {
        return;
    }
    if (worldInfo->getIsRaining())
    {
        rainingStrength = 1.0f;
        if (worldInfo->getIsThundering())
        {
            thunderingStrength = 1.0f;
        }
    }
}

void World::updateWeather()
{
    // Pocket worlds have no weather cycle.
    if (!worldProvider->hasWeather() || isPocketWorldFeature())
    {
        prevRainingStrength = rainingStrength = 0.0f;
        prevThunderingStrength = thunderingStrength = 0.0f;
        lastLightningBolt = 0;
        lightningFlash = 0;
        return;
    }
    if (lastLightningBolt > 0)
    {
        lastLightningBolt--;
    }
    int i = worldInfo->getThunderTime();
    if (i <= 0)
    {
        if (worldInfo->getIsThundering())
        {
            worldInfo->setThunderTime(rand->nextInt(12000) + 3600);
        }
        else
        {
            worldInfo->setThunderTime(rand->nextInt(0x29040) + 12000);
        }
    }
    else
    {
        i--;
        worldInfo->setThunderTime(i);
        if (i <= 0)
        {
            worldInfo->setIsThundering(!worldInfo->getIsThundering());
        }
    }
    int j = worldInfo->getRainTime();
    if (j <= 0)
    {
        if (worldInfo->getIsRaining())
        {
            worldInfo->setRainTime(rand->nextInt(12000) + 12000);
        }
        else
        {
            worldInfo->setRainTime(rand->nextInt(0x29040) + 12000);
        }
    }
    else
    {
        j--;
        worldInfo->setRainTime(j);
        if (j <= 0)
        {
            worldInfo->setIsRaining(!worldInfo->getIsRaining());
        }
    }
    prevRainingStrength = rainingStrength;
    if (worldInfo->getIsRaining())
    {
        rainingStrength += 0.01f;
    }
    else
    {
        rainingStrength -= 0.01f;
    }
    if (rainingStrength < 0.0f)
    {
        rainingStrength = 0.0f;
    }
    if (rainingStrength > 1.0f)
    {
        rainingStrength = 1.0f;
    }
    prevThunderingStrength = thunderingStrength;
    if (worldInfo->getIsThundering())
    {
        thunderingStrength += 0.01f;
    }
    else
    {
        thunderingStrength -= 0.01f;
    }
    if (thunderingStrength < 0.0f)
    {
        thunderingStrength = 0.0f;
    }
    if (thunderingStrength > 1.0f)
    {
        thunderingStrength = 1.0f;
    }
}

void World::stopPrecipitation()
{
    worldInfo->setRainTime(0);
    worldInfo->setIsRaining(false);
    worldInfo->setThunderTime(0);
    worldInfo->setIsThundering(false);
}

void World::updateBlocksAndPlayCaveSounds()
{
    positionsToUpdate.clear();
    Profiler::startSection("buildList");
    for (int i = 0; i < static_cast<int>(playerEntities.size()); i++)
    {
        EntityPlayer* entityplayer = playerEntities[i];
        int l = MathHelper::floor_double(entityplayer->posX / 16.0);
        int i1 = MathHelper::floor_double(entityplayer->posZ / 16.0);
        std::int8_t byte0 = 7;
        for (int k1 = -byte0; k1 <= byte0; k1++)
        {
            for (int i2 = -byte0; i2 <= byte0; i2++)
            {
                positionsToUpdate.insert(ChunkCoordIntPair(k1 + l, i2 + i1));
            }
        }
    }
    if (soundCounter > 0)
    {
        soundCounter--;
    }
    int j = 0;
    int k = 0;
    Profiler::endSection();
    for (const ChunkCoordIntPair& chunkcoordintpair : positionsToUpdate)
    {
        int j1 = chunkcoordintpair.chunkXPos * 16;
        int l1 = chunkcoordintpair.chunkZPos * 16;
        Profiler::startSection("getChunk");
        Chunk* chunk = getChunkFromChunkCoords(chunkcoordintpair.chunkXPos, chunkcoordintpair.chunkZPos);
        Profiler::endStartSection("tickChunk");
        if (chunk == nullptr || chunk->isEmpty())
        {
            Profiler::endSection();
            continue;
        }
        chunk->updateSkylight();
        Profiler::endStartSection("moodSound");
        if (soundCounter == 0)
        {
            updateLCG = static_cast<int>(static_cast<std::uint32_t>(updateLCG) * 3u + 0x3c6ef35fu);
            int j2 = updateLCG >> 2;
            int j3 = j2 & 0xf;
            int j4 = j2 >> 8 & 0xf;
            int j5 = j2 >> 16 & worldMaxY;
            int j6 = chunk->getBlockID(j3, j5, j4);
            j3 += j1;
            j4 += l1;
            if (j6 == 0 && getFullBlockLightValue(j3, j5, j4) <= rand->nextInt(8) && getSavedLightValue(EnumSkyBlock::Sky, j3, j5, j4) <= 0)
            {
                EntityPlayer* entityplayer1 = getClosestPlayer((double)j3 + 0.5, (double)j5 + 0.5, (double)j4 + 0.5, 8.0);
                if (entityplayer1 != nullptr && entityplayer1->getDistanceSq((double)j3 + 0.5, (double)j5 + 0.5, (double)j4 + 0.5) > 4.0)
                {
                    playSoundEffect((double)j3 + 0.5, (double)j5 + 0.5, (double)j4 + 0.5, "ambient.cave.cave", 0.7f, 0.8f + rand->nextFloat() * 0.2f);
                    soundCounter = rand->nextInt(12000) + 6000;
                }
            }
        }
        Profiler::endStartSection("thunder");
        if (rand->nextInt(0x186a0) == 0 && isRaining() && getIsThundering())
        {
            updateLCG = static_cast<int>(static_cast<std::uint32_t>(updateLCG) * 3u + 0x3c6ef35fu);
            int k2 = updateLCG >> 2;
            int k3 = j1 + (k2 & 0xf);
            int k4 = l1 + (k2 >> 8 & 0xf);
            int k5 = getPrecipitationHeight(k3, k4);
            if (canLightningStrikeAt(k3, k5, k4))
            {
                addWeatherEffect(new EntityLightningBolt(this, k3, k5, k4));
                lastLightningBolt = 2;
            }
        }
        Profiler::endStartSection("iceandsnow");
        if (rand->nextInt(16) == 0)
        {
            updateLCG = static_cast<int>(static_cast<std::uint32_t>(updateLCG) * 3u + 0x3c6ef35fu);
            int l2 = updateLCG >> 2;
            int l3 = l2 & 0xf;
            int l4 = l2 >> 8 & 0xf;
            int l5 = getPrecipitationHeight(l3 + j1, l4 + l1);
            if (func_40481_q(l3 + j1, l5 - 1, l4 + l1))
            {
                setBlockWithNotify(l3 + j1, l5 - 1, l4 + l1, Block::ice->blockID);
            }
            if (isRaining() && canSnowAt(l3 + j1, l5, l4 + l1))
            {
                setBlockWithNotify(l3 + j1, l5, l4 + l1, Block::snow->blockID);
            }
        }
        Profiler::endStartSection("checkLight");
        updateAllLightTypes(j1 + rand->nextInt(16), rand->nextInt(worldHeight), l1 + rand->nextInt(16));
        Profiler::endStartSection("tickTiles");
        for (int i3 = 0; i3 < 20; i3++)
        {
            updateLCG = static_cast<int>(static_cast<std::uint32_t>(updateLCG) * 3u + 0x3c6ef35fu);
            int i4 = updateLCG >> 2;
            int i5 = i4 & 0xf;
            int i6 = i4 >> 8 & 0xf;
            int k6 = i4 >> 16 & worldMaxY;
            int l6 = chunk->blocks[i5 << xShift | i6 << heightShift | k6] & 0xff;
            k++;
            if (Block::tickOnLoad[l6])
            {
                j++;
                Block::blocksList[l6]->updateTick(this, i5 + j1, k6, i6 + l1, *rand);
            }
        }
        Profiler::endSection();
    }
}

bool World::func_40471_p(int i, int j, int k)
{
    return isBlockHydrated(i, j, k, false);
}

bool World::func_40481_q(int i, int j, int k)
{
    return isBlockHydrated(i, j, k, true);
}

bool World::isPrecipitationColdAt(int i, int j, int k)
{
    WorldChunkManager* manager = getWorldChunkManager();
    if (dynamic_cast<WorldChunkManagerBeta*>(manager) != nullptr)
    {
        BiomeGenBase* biome = manager->getBiomeGenAt(i, k);
        ClimateBiome* climate = dynamic_cast<ClimateBiome*>(biome);
        if (climate != nullptr)
        {
            return climate->kind == ClimateBiomeKind::BETA_TAIGA || climate->kind == ClimateBiomeKind::BETA_ICE_DESERT || climate->kind == ClimateBiomeKind::BETA_TUNDRA;
        }
        return biome != nullptr && biome->getEnableSnow();
    }
    if (dynamic_cast<WorldChunkManagerPocket*>(manager) != nullptr)
    {
        BiomeGenBase* biome = manager->getBiomeGenAt(i, k);
        ClimateBiome* climate = dynamic_cast<ClimateBiome*>(biome);
        if (climate != nullptr)
        {
            return climate->kind == ClimateBiomeKind::POCKET_TAIGA || climate->kind == ClimateBiomeKind::POCKET_ICE_DESERT || climate->kind == ClimateBiomeKind::POCKET_TUNDRA;
        }
        return biome != nullptr && biome->getEnableSnow();
    }
    return manager->getTemperature(i, j, k) <= 0.15f;
}

bool World::isBlockHydrated(int i, int j, int k, bool flag)
{
    if (!isPrecipitationColdAt(i, j, k))
    {
        return false;
    }
    if (j >= 0 && j < worldHeight && getSavedLightValue(EnumSkyBlock::Block, i, j, k) < 10)
    {
        int l = getBlockId(i, j, k);
        if ((l == Block::waterStill->blockID || l == Block::waterMoving->blockID) && getBlockMetadata(i, j, k) == 0)
        {
            if (!flag)
            {
                return true;
            }
            bool flag1 = true;
            if (flag1 && getBlockMaterial(i - 1, j, k) != Material::water)
            {
                flag1 = false;
            }
            if (flag1 && getBlockMaterial(i + 1, j, k) != Material::water)
            {
                flag1 = false;
            }
            if (flag1 && getBlockMaterial(i, j, k - 1) != Material::water)
            {
                flag1 = false;
            }
            if (flag1 && getBlockMaterial(i, j, k + 1) != Material::water)
            {
                flag1 = false;
            }
            if (!flag1)
            {
                return true;
            }
        }
    }
    return false;
}

bool World::canSnowAt(int i, int j, int k)
{
    if (!isPrecipitationColdAt(i, j, k))
    {
        return false;
    }
    if (j >= 0 && j < worldHeight && getSavedLightValue(EnumSkyBlock::Block, i, j, k) < 10)
    {
        int l = getBlockId(i, j - 1, k);
        int i1 = getBlockId(i, j, k);
        if (i1 == 0 && Block::snow->canPlaceBlockAt(this, i, j, k) && l != 0 && l != Block::ice->blockID && Block::blocksList[l]->blockMaterial->getIsSolid())
        {
            return true;
        }
    }
    return false;
}

void World::updateAllLightTypes(int i, int j, int k)
{
    if (!worldProvider->hasNoSky)
    {
        updateLightByType(EnumSkyBlock::Sky, i, j, k);
    }
    updateLightByType(EnumSkyBlock::Block, i, j, k);
}

int World::computeSkyLightValue(int i, int j, int k, int l, int i1, int j1)
{
    (void)i;
    (void)i1;
    int k1 = 0;
    if (canBlockSeeTheSky(j, k, l))
    {
        k1 = 15;
    }
    else
    {
        if (j1 == 0)
        {
            j1 = 1;
        }
        for (int l1 = 0; l1 < 6; l1++)
        {
            int i2 = (l1 % 2) * 2 - 1;
            int j2 = j + (((l1 / 2) % 3) / 2) * i2;
            int k2 = k + (((l1 / 2 + 1) % 3) / 2) * i2;
            int l2 = l + (((l1 / 2 + 2) % 3) / 2) * i2;
            int i3 = getSavedLightValue(EnumSkyBlock::Sky, j2, k2, l2) - j1;
            if (i3 > k1)
            {
                k1 = i3;
            }
        }
    }
    return k1;
}

int World::computeBlockLightValue(int i, int j, int k, int l, int i1, int j1)
{
    (void)i;
    int k1 = Block::lightValue[i1];
    int l1 = getSavedLightValue(EnumSkyBlock::Block, j - 1, k, l) - j1;
    int i2 = getSavedLightValue(EnumSkyBlock::Block, j + 1, k, l) - j1;
    int j2 = getSavedLightValue(EnumSkyBlock::Block, j, k - 1, l) - j1;
    int k2 = getSavedLightValue(EnumSkyBlock::Block, j, k + 1, l) - j1;
    int l2 = getSavedLightValue(EnumSkyBlock::Block, j, k, l - 1) - j1;
    int i3 = getSavedLightValue(EnumSkyBlock::Block, j, k, l + 1) - j1;
    if (l1 > k1)
    {
        k1 = l1;
    }
    if (i2 > k1)
    {
        k1 = i2;
    }
    if (j2 > k1)
    {
        k1 = j2;
    }
    if (k2 > k1)
    {
        k1 = k2;
    }
    if (l2 > k1)
    {
        k1 = l2;
    }
    if (i3 > k1)
    {
        k1 = i3;
    }
    return k1;
}

void World::updateLightByType(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    // Console lighting engine skips blocks outside the level.
    const bool finite = isFiniteWorld();
    if (finite && !isWithinWorldBounds(i, k))
    {
        return;
    }
    const int worldMinXZ = finite ? getWorldMinBlock() : 0;
    const int worldMaxXZ = finite ? getWorldMaxBlock() : 0;
    const auto insideWorld = [finite, worldMinXZ, worldMaxXZ](int x, int z)
    {
        return !finite || (x >= worldMinXZ && x < worldMaxXZ && z >= worldMinXZ && z < worldMaxXZ);
    };
    if (!doChunksNearChunkExist(i, j, k, 17))
    {
        return;
    }
    int l = 0;
    int i1 = 0;
    int j1 = getSavedLightValue(enumskyblock, i, j, k);
    int l1 = 0;
    int j2 = j1;
    int i3 = getBlockId(i, j, k);
    int l3 = Block::lightOpacity[i3];
    if (l3 == 0)
    {
        l3 = 1;
    }
    int k4 = 0;
    if (enumskyblock == EnumSkyBlock::Sky)
    {
        k4 = computeSkyLightValue(j2, i, j, k, i3, l3);
    }
    else
    {
        k4 = computeBlockLightValue(j2, i, j, k, i3, l3);
    }
    l1 = k4;
    if (l1 > j1)
    {
        lightUpdateBlockList[i1++] = 0x20820;
    }
    else if (l1 < j1)
    {
        if (enumskyblock == EnumSkyBlock::Block)
        {
        }
        lightUpdateBlockList[i1++] = 0x20820 + (j1 << 18);
        do
        {
            if (l >= i1)
            {
                break;
            }
            int k2 = lightUpdateBlockList[l++];
            int j3 = ((k2 & 0x3f) - 32) + i;
            int i4 = ((k2 >> 6 & 0x3f) - 32) + j;
            int l4 = ((k2 >> 12 & 0x3f) - 32) + k;
            int j5 = k2 >> 18 & 0xf;
            int l5 = getSavedLightValue(enumskyblock, j3, i4, l4);
            if (l5 == j5)
            {
                setLightValue(enumskyblock, j3, i4, l4, 0);
                if (j5 > 0)
                {
                    int k6 = j3 - i;
                    int i7 = i4 - j;
                    int k7 = l4 - k;
                    if (k6 < 0)
                    {
                        k6 = -k6;
                    }
                    if (i7 < 0)
                    {
                        i7 = -i7;
                    }
                    if (k7 < 0)
                    {
                        k7 = -k7;
                    }
                    if (k6 + i7 + k7 < 17 && insideWorld(j3, l4))
                    {
                        int i8 = 0;
                        while (i8 < 6)
                        {
                            int j8 = (i8 % 2) * 2 - 1;
                            int k8 = j3 + (((i8 / 2) % 3) / 2) * j8;
                            int l8 = i4 + (((i8 / 2 + 1) % 3) / 2) * j8;
                            int i9 = l4 + (((i8 / 2 + 2) % 3) / 2) * j8;
                            int i6 = getSavedLightValue(enumskyblock, k8, l8, i9);
                            int j9 = Block::lightOpacity[getBlockId(k8, l8, i9)];
                            if (j9 == 0)
                            {
                                j9 = 1;
                            }
                            if (i6 == j5 - j9 && i1 < static_cast<int>(lightUpdateBlockList.size()))
                            {
                                lightUpdateBlockList[i1++] = (k8 - i) + 32 + (((l8 - j) + 32) << 6) + (((i9 - k) + 32) << 12) + ((j5 - j9) << 18);
                            }
                            i8++;
                        }
                    }
                }
            }
        }
        while (true);
        l = 0;
    }
    do
    {
        if (l >= i1)
        {
            break;
        }
        int k1 = lightUpdateBlockList[l++];
        int i2 = ((k1 & 0x3f) - 32) + i;
        int l2 = ((k1 >> 6 & 0x3f) - 32) + j;
        int k3 = ((k1 >> 12 & 0x3f) - 32) + k;
        int j4 = getSavedLightValue(enumskyblock, i2, l2, k3);
        int i5 = getBlockId(i2, l2, k3);
        int k5 = Block::lightOpacity[i5];
        if (k5 == 0)
        {
            k5 = 1;
        }
        int j6 = 0;
        if (enumskyblock == EnumSkyBlock::Sky)
        {
            j6 = computeSkyLightValue(j4, i2, l2, k3, i5, k5);
        }
        else
        {
            j6 = computeBlockLightValue(j4, i2, l2, k3, i5, k5);
        }
        if (j6 != j4)
        {
            setLightValue(enumskyblock, i2, l2, k3, j6);
            if (j6 > j4)
            {
                int l6 = i2 - i;
                int j7 = l2 - j;
                int l7 = k3 - k;
                if (l6 < 0)
                {
                    l6 = -l6;
                }
                if (j7 < 0)
                {
                    j7 = -j7;
                }
                if (l7 < 0)
                {
                    l7 = -l7;
                }
                if (l6 + j7 + l7 < 17 && i1 < static_cast<int>(lightUpdateBlockList.size()) - 6 && insideWorld(i2, k3))
                {
                    if (getSavedLightValue(enumskyblock, i2 - 1, l2, k3) < j6)
                    {
                        lightUpdateBlockList[i1++] = (i2 - 1 - i) + 32 + (((l2 - j) + 32) << 6) + (((k3 - k) + 32) << 12);
                    }
                    if (getSavedLightValue(enumskyblock, i2 + 1, l2, k3) < j6)
                    {
                        lightUpdateBlockList[i1++] = ((i2 + 1) - i) + 32 + (((l2 - j) + 32) << 6) + (((k3 - k) + 32) << 12);
                    }
                    if (getSavedLightValue(enumskyblock, i2, l2 - 1, k3) < j6)
                    {
                        lightUpdateBlockList[i1++] = (i2 - i) + 32 + (((l2 - 1 - j) + 32) << 6) + (((k3 - k) + 32) << 12);
                    }
                    if (getSavedLightValue(enumskyblock, i2, l2 + 1, k3) < j6)
                    {
                        lightUpdateBlockList[i1++] = (i2 - i) + 32 + ((((l2 + 1) - j) + 32) << 6) + (((k3 - k) + 32) << 12);
                    }
                    if (getSavedLightValue(enumskyblock, i2, l2, k3 - 1) < j6)
                    {
                        lightUpdateBlockList[i1++] = (i2 - i) + 32 + (((l2 - j) + 32) << 6) + (((k3 - 1 - k) + 32) << 12);
                    }
                    if (getSavedLightValue(enumskyblock, i2, l2, k3 + 1) < j6)
                    {
                        lightUpdateBlockList[i1++] = (i2 - i) + 32 + (((l2 - j) + 32) << 6) + ((((k3 + 1) - k) + 32) << 12);
                    }
                }
            }
        }
    }
    while (true);
}

bool World::tickUpdates(bool flag)
{
    int i = static_cast<int>(scheduledTickTreeSet.size());
    if (i != static_cast<int>(scheduledTickSet.size()))
    {
        throw std::runtime_error("TickNextTick list out of synch");
    }
    if (i > 1000)
    {
        i = 1000;
    }
    for (int j = 0; j < i; j++)
    {
        NextTickListEntry* nextticklistentry = *scheduledTickTreeSet.begin();
        if (!flag && nextticklistentry->scheduledTime > worldInfo->getWorldTime())
        {
            break;
        }
        scheduledTickTreeSet.erase(nextticklistentry);
        scheduledTickSet.erase(nextticklistentry);
        std::int8_t byte0 = 8;
        if (!checkChunksExist(nextticklistentry->xCoord - byte0, nextticklistentry->yCoord - byte0, nextticklistentry->zCoord - byte0, nextticklistentry->xCoord + byte0, nextticklistentry->yCoord + byte0, nextticklistentry->zCoord + byte0))
        {
            delete nextticklistentry;
            continue;
        }
        int k = getBlockId(nextticklistentry->xCoord, nextticklistentry->yCoord, nextticklistentry->zCoord);
        if (k == nextticklistentry->blockID && k > 0)
        {
            Block::blocksList[k]->updateTick(this, nextticklistentry->xCoord, nextticklistentry->yCoord, nextticklistentry->zCoord, *rand);
        }
        // The entry was erased from both sets above; nothing else owns it.
        delete nextticklistentry;
    }
    return !scheduledTickTreeSet.empty();
}

std::vector<NextTickListEntry*>* World::func_41081_a(Chunk* chunk, bool flag)
{
    std::vector<NextTickListEntry*>* arraylist = nullptr;
    ChunkCoordIntPair chunkcoordintpair = chunk->getChunkCoordIntPair();
    int i = chunkcoordintpair.chunkXPos << 4;
    int j = i + 16;
    int k = chunkcoordintpair.chunkZPos << 4;
    int l = k + 16;
    auto it = scheduledTickSet.begin();
    while (it != scheduledTickSet.end())
    {
        NextTickListEntry* nextticklistentry = *it;
        if (nextticklistentry->xCoord >= i && nextticklistentry->xCoord < j && nextticklistentry->zCoord >= k && nextticklistentry->zCoord < l)
        {
            if (flag)
            {
                scheduledTickTreeSet.erase(nextticklistentry);
                it = scheduledTickSet.erase(it);
            }
            else
            {
                ++it;
            }
            if (arraylist == nullptr)
            {
                arraylist = new std::vector<NextTickListEntry*>();
            }
            arraylist->push_back(nextticklistentry);
        }
        else
        {
            ++it;
        }
    }
    return arraylist;
}

void World::randomDisplayUpdates(int i, int j, int k)
{
    std::int8_t byte0 = 16;
    Random random;
    for (int l = 0; l < 1000; l++)
    {
        int i1 = (i + rand->nextInt(byte0)) - rand->nextInt(byte0);
        int j1 = (j + rand->nextInt(byte0)) - rand->nextInt(byte0);
        int k1 = (k + rand->nextInt(byte0)) - rand->nextInt(byte0);
        int l1 = getBlockId(i1, j1, k1);
        if (l1 == 0 && rand->nextInt(8) > j1 && worldProvider->func_46064_i())
        {
            spawnParticle("depthsuspend", (double)((float)i1 + rand->nextFloat()), (double)((float)j1 + rand->nextFloat()), (double)((float)k1 + rand->nextFloat()), 0.0, 0.0, 0.0);
            continue;
        }
        if (l1 > 0)
        {
            Block::blocksList[l1]->randomDisplayTick(this, i1, j1, k1, random);
        }
    }
}

std::vector<Entity*>& World::getEntitiesWithinAABBExcludingEntity(Entity* entity, AxisAlignedBB* axisalignedbb)
{
    entitiesWithinAABBExcludingEntity.clear();
    if (axisalignedbb == nullptr ||
        !std::isfinite(axisalignedbb->minX) || !std::isfinite(axisalignedbb->minY) || !std::isfinite(axisalignedbb->minZ) ||
        !std::isfinite(axisalignedbb->maxX) || !std::isfinite(axisalignedbb->maxY) || !std::isfinite(axisalignedbb->maxZ))
    {
        return entitiesWithinAABBExcludingEntity;
    }
    int i = MathHelper::floor_double((axisalignedbb->minX - 2.0) / 16.0);
    int j = MathHelper::floor_double((axisalignedbb->maxX + 2.0) / 16.0);
    int k = MathHelper::floor_double((axisalignedbb->minZ - 2.0) / 16.0);
    int l = MathHelper::floor_double((axisalignedbb->maxZ + 2.0) / 16.0);
    // A wild AABB must never make this walk a chunk range of millions and generate chunks
    // until we run out of memory. Finite worlds are clamped to their own chunks too.
    if (isFiniteWorld())
    {
        i = std::max(i, getWorldMinChunk());
        k = std::max(k, getWorldMinChunk());
        j = std::min(j, getWorldMaxChunk() - 1);
        l = std::min(l, getWorldMaxChunk() - 1);
    }
    const std::int64_t maxChunks = 4096;
    if (static_cast<std::int64_t>(j - i + 1) * static_cast<std::int64_t>(l - k + 1) > maxChunks)
    {
        return entitiesWithinAABBExcludingEntity;
    }
    for (int i1 = i; i1 <= j; i1++)
    {
        for (int j1 = k; j1 <= l; j1++)
        {
            if (chunkExists(i1, j1))
            {
                getChunkFromChunkCoords(i1, j1)->getEntitiesWithinAABBForEntity(entity, axisalignedbb, entitiesWithinAABBExcludingEntity);
            }
        }
    }
    return entitiesWithinAABBExcludingEntity;
}

std::vector<Entity*>& World::getLoadedEntityList()
{
    return loadedEntityList;
}

void World::updateTileEntityChunkAndDoNothing(int i, int j, int k, TileEntity* tileentity)
{
    if (blockExists(i, j, k))
    {
        getChunkFromBlockCoords(i, k)->setChunkModified();
    }
    for (int l = 0; l < static_cast<int>(worldAccesses.size()); l++)
    {
        worldAccesses[l]->doNothingWithTileEntity(i, j, k, tileentity);
    }
}

void World::addLoadedEntities(const std::vector<Entity*>& list)
{
    // A chunk's entity buckets are handed over on every onChunkLoad. Appending
    // blindly listed a mob twice whenever a chunk was re-loaded before the
    // unload queue had been processed, which made it tick twice and could
    // surface as a duplicate after the chunk was saved and read back.
    for (Entity* entity : list)
    {
        if (entity == nullptr ||
            std::find(loadedEntityList.begin(), loadedEntityList.end(), entity) != loadedEntityList.end())
        {
            continue;
        }
        loadedEntityList.push_back(entity);
        obtainEntitySkin(entity);
    }
}

void World::takePicture(EntityCamera* camera)
{
    for (int i = 0; i < static_cast<int>(worldAccesses.size()); i++)
    {
        worldAccesses[i]->takePicture(camera);
    }
}

void World::unloadEntities(const std::vector<Entity*>& list)
{
    // A player is never unloaded with the chunk it stands in. The chunk cache
    // can evict the column under a player (a long trip, a teleport, a dimension
    // change), and dropping the player from loadedEntityList stops
    // updateEntities from ticking it for the rest of the session: the player
    // freezes in place, stops being rendered and never rejoins the world.
    for (Entity* entity : list)
    {
        if (entity == nullptr || dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            continue;
        }
        unloadedEntityList.push_back(entity);
    }
}

void World::dropOldChunks()
{
    while (chunkProvider->unload100OldestChunks())
    {
    }
}

bool World::canBlockBePlacedAt(int i, int j, int k, int l, bool flag, int i1)
{
    if (!isWithinWorldBounds(j, l))
    {
        return false;
    }
    int j1 = getBlockId(j, k, l);
    Block* block = Block::blocksList[j1];
    Block* block1 = Block::blocksList[i];
    AxisAlignedBB* axisalignedbb = block1->getCollisionBoundingBoxFromPool(this, j, k, l);
    if (flag)
    {
        axisalignedbb = nullptr;
    }
    if (axisalignedbb != nullptr && !checkIfAABBIsClear(axisalignedbb))
    {
        return false;
    }
    if (block == Block::waterMoving || block == Block::waterStill || block == Block::lavaMoving || block == Block::lavaStill || block == Block::fire || block == Block::snow || block == Block::vine)
    {
        block = nullptr;
    }
    return i > 0 && block == nullptr && block1->canPlaceBlockOnSide(this, j, k, l, i1);
}

bool World::isBlockProvidingPowerTo(int i, int j, int k, int l)
{
    int i1 = getBlockId(i, j, k);
    if (i1 == 0)
    {
        return false;
    }
    return Block::blocksList[i1]->isIndirectlyPoweringTo(this, i, j, k, l);
}

bool World::isBlockGettingPowered(int i, int j, int k)
{
    if (isBlockProvidingPowerTo(i, j - 1, k, 0))
    {
        return true;
    }
    if (isBlockProvidingPowerTo(i, j + 1, k, 1))
    {
        return true;
    }
    if (isBlockProvidingPowerTo(i, j, k - 1, 2))
    {
        return true;
    }
    if (isBlockProvidingPowerTo(i, j, k + 1, 3))
    {
        return true;
    }
    if (isBlockProvidingPowerTo(i - 1, j, k, 4))
    {
        return true;
    }
    return isBlockProvidingPowerTo(i + 1, j, k, 5);
}

bool World::isBlockIndirectlyProvidingPowerTo(int i, int j, int k, int l)
{
    if (isBlockNormalCube(i, j, k))
    {
        return isBlockGettingPowered(i, j, k);
    }
    int i1 = getBlockId(i, j, k);
    if (i1 == 0)
    {
        return false;
    }
    return Block::blocksList[i1]->isPoweringTo(this, i, j, k, l);
}

bool World::isBlockIndirectlyGettingPowered(int i, int j, int k)
{
    if (isBlockIndirectlyProvidingPowerTo(i, j - 1, k, 0))
    {
        return true;
    }
    if (isBlockIndirectlyProvidingPowerTo(i, j + 1, k, 1))
    {
        return true;
    }
    if (isBlockIndirectlyProvidingPowerTo(i, j, k - 1, 2))
    {
        return true;
    }
    if (isBlockIndirectlyProvidingPowerTo(i, j, k + 1, 3))
    {
        return true;
    }
    if (isBlockIndirectlyProvidingPowerTo(i - 1, j, k, 4))
    {
        return true;
    }
    return isBlockIndirectlyProvidingPowerTo(i + 1, j, k, 5);
}

PathEntity* World::getPathToEntity(Entity* entity, Entity* entity1, float f)
{
    Profiler::startSection("pathfind");
    int i = MathHelper::floor_double(entity->posX);
    int j = MathHelper::floor_double(entity->posY);
    int k = MathHelper::floor_double(entity->posZ);
    int l = (int)(f + 16.0f);
    int i1 = i - l;
    int j1 = j - l;
    int k1 = k - l;
    int l1 = i + l;
    int i2 = j + l;
    int j2 = k + l;
    ChunkCache chunkcache(this, i1, j1, k1, l1, i2, j2);
    PathFinder pathfinder(&chunkcache);
    PathEntity* pathentity = pathfinder.createEntityPathTo(entity, entity1, f);
    Profiler::endSection();
    return pathentity;
}

PathEntity* World::getEntityPathToXYZ(Entity* entity, int i, int j, int k, float f)
{
    Profiler::startSection("pathfind");
    int l = MathHelper::floor_double(entity->posX);
    int i1 = MathHelper::floor_double(entity->posY);
    int j1 = MathHelper::floor_double(entity->posZ);
    int k1 = (int)(f + 8.0f);
    int l1 = l - k1;
    int i2 = i1 - k1;
    int j2 = j1 - k1;
    int k2 = l + k1;
    int l2 = i1 + k1;
    int i3 = j1 + k1;
    ChunkCache chunkcache(this, l1, i2, j2, k2, l2, i3);
    PathFinder pathfinder(&chunkcache);
    PathEntity* pathentity = pathfinder.createEntityPathTo(entity, i, j, k, f);
    Profiler::endSection();
    return pathentity;
}

EntityPlayer* World::getClosestPlayerToEntity(Entity* entity, double d)
{
    return getClosestPlayer(entity->posX, entity->posY, entity->posZ, d);
}

EntityPlayer* World::getClosestPlayer(double d, double d1, double d2, double d3)
{
    double d4 = -1.0;
    EntityPlayer* entityplayer = nullptr;
    for (int i = 0; i < static_cast<int>(playerEntities.size()); i++)
    {
        EntityPlayer* entityplayer1 = playerEntities[i];
        double d5 = entityplayer1->getDistanceSq(d, d1, d2);
        if ((d3 < 0.0 || d5 < d3 * d3) && (d4 == -1.0 || d5 < d4))
        {
            d4 = d5;
            entityplayer = entityplayer1;
        }
    }
    return entityplayer;
}

EntityPlayer* World::getClosestVulnerablePlayerToEntity(Entity* entity, double d)
{
    return getClosestVulnerablePlayer(entity->posX, entity->posY, entity->posZ, d);
}

EntityPlayer* World::getClosestVulnerablePlayer(double d, double d1, double d2, double d3)
{
    double d4 = -1.0;
    EntityPlayer* entityplayer = nullptr;
    for (int i = 0; i < static_cast<int>(playerEntities.size()); i++)
    {
        EntityPlayer* entityplayer1 = playerEntities[i];
        if (entityplayer1->capabilities->disableDamage)
        {
            continue;
        }
        double d5 = entityplayer1->getDistanceSq(d, d1, d2);
        if ((d3 < 0.0 || d5 < d3 * d3) && (d4 == -1.0 || d5 < d4))
        {
            d4 = d5;
            entityplayer = entityplayer1;
        }
    }
    return entityplayer;
}

Explosion* World::createExplosion(Entity* entity, double d, double d1, double d2, float f)
{
    return newExplosion(entity, d, d1, d2, f, false);
}

Explosion* World::newExplosion(Entity* entity, double d, double d1, double d2, float f, bool flag)
{
    Explosion* explosion = new Explosion(this, entity, d, d1, d2, f);
    explosion->isFlaming = flag;
    explosion->doExplosionA();
    explosion->doExplosionB(true);
    return explosion;
}

void World::setChunkData(int i, int j, int k, int l, int i1, int j1, std::uint8_t* abyte0)
{
    int k1 = i >> 4;
    int l1 = k >> 4;
    int i2 = ((i + l) - 1) >> 4;
    int j2 = ((k + j1) - 1) >> 4;
    int k2 = 0;
    int l2 = j;
    int i3 = j + i1;
    if (l2 < 0)
    {
        l2 = 0;
    }
    if (i3 > worldHeight)
    {
        i3 = worldHeight;
    }
    for (int j3 = k1; j3 <= i2; j3++)
    {
        int k3 = i - j3 * 16;
        int l3 = (i + l) - j3 * 16;
        if (k3 < 0)
        {
            k3 = 0;
        }
        if (l3 > 16)
        {
            l3 = 16;
        }
        for (int i4 = l1; i4 <= j2; i4++)
        {
            int j4 = k - i4 * 16;
            int k4 = (k + j1) - i4 * 16;
            if (j4 < 0)
            {
                j4 = 0;
            }
            if (k4 > 16)
            {
                k4 = 16;
            }
            k2 = getChunkFromChunkCoords(j3, i4)->setChunkData(abyte0, k3, l2, j4, l3, i3, k4, k2);
            markBlocksDirty(j3 * 16 + k3, l2, i4 * 16 + j4, j3 * 16 + l3, i3, i4 * 16 + k4);
        }
    }
}

void World::sendQuittingDisconnectingPacket()
{
}

void World::checkSessionLock()
{
    saveHandler->checkSessionLock();
}

void World::setWorldTime(std::int64_t l)
{
    worldInfo->setWorldTime(l);
}

std::int64_t World::getWorldSeed()
{
    return worldInfo->getRandomSeed();
}

std::int64_t World::getWorldTime()
{
    return worldInfo->getWorldTime();
}

ChunkCoordinates World::getSpawnPoint()
{
    return ChunkCoordinates(worldInfo->getSpawnX(), worldInfo->getSpawnY(), worldInfo->getSpawnZ());
}

void World::setSpawnPoint(const ChunkCoordinates& chunkcoordinates)
{
    worldInfo->setSpawn(chunkcoordinates.posX, chunkcoordinates.posY, chunkcoordinates.posZ);
}

void World::joinEntityInSurroundings(Entity* entity)
{
    int i = MathHelper::floor_double(entity->posX / 16.0);
    int j = MathHelper::floor_double(entity->posZ / 16.0);
    std::int8_t byte0 = 2;
    for (int k = i - byte0; k <= i + byte0; k++)
    {
        for (int l = j - byte0; l <= j + byte0; l++)
        {
            getChunkFromChunkCoords(k, l);
        }
    }
    if (std::find(loadedEntityList.begin(), loadedEntityList.end(), entity) == loadedEntityList.end())
    {
        loadedEntityList.push_back(entity);
    }
}

bool World::canMineBlock(EntityPlayer* entityplayer, int i, int j, int k)
{
    (void)entityplayer;
    (void)i;
    (void)j;
    (void)k;
    return true;
}

void World::setEntityState(Entity* entity, std::int8_t byte0)
{
    (void)entity;
    (void)byte0;
}

void World::updateEntityList()
{
    for (Entity* entity : unloadedEntityList)
    {
        loadedEntityList.erase(std::remove(loadedEntityList.begin(), loadedEntityList.end(), entity), loadedEntityList.end());
    }
    for (int i = 0; i < static_cast<int>(unloadedEntityList.size()); i++)
    {
        Entity* entity = unloadedEntityList[i];
        int l = entity->chunkCoordX;
        int j1 = entity->chunkCoordZ;
        if (entity->addedToChunk && chunkExists(l, j1))
        {
            getChunkFromChunkCoords(l, j1)->removeEntity(entity);
        }
    }
    for (int j = 0; j < static_cast<int>(unloadedEntityList.size()); j++)
    {
        releaseEntitySkin(unloadedEntityList[j]);
    }
    unloadedEntityList.clear();
    for (int k = 0; k < static_cast<int>(loadedEntityList.size()); k++)
    {
        Entity* entity1 = loadedEntityList[k];
        if (entity1->ridingEntity != nullptr)
        {
            if (!entity1->ridingEntity->isDead && entity1->ridingEntity->riddenByEntity == entity1)
            {
                continue;
            }
            entity1->ridingEntity->riddenByEntity = nullptr;
            entity1->ridingEntity = nullptr;
        }
        if (!entity1->isDead)
        {
            continue;
        }
        int i1 = entity1->chunkCoordX;
        int k1 = entity1->chunkCoordZ;
        if (entity1->addedToChunk && chunkExists(i1, k1))
        {
            getChunkFromChunkCoords(i1, k1)->removeEntity(entity1);
        }
        loadedEntityList.erase(loadedEntityList.begin() + k--);
        releaseEntitySkin(entity1);
    }
}

IChunkProvider* World::getIChunkProvider()
{
    return chunkProvider;
}

void World::playNoteAt(int i, int j, int k, int l, int i1)
{
    int j1 = getBlockId(i, j, k);
    if (j1 > 0)
    {
        Block::blocksList[j1]->powerBlock(this, i, j, k, l, i1);
    }
}

ISaveHandler* World::getSaveHandler()
{
    return saveHandler;
}

WorldInfo* World::getWorldInfo()
{
    return worldInfo;
}

bool World::isBetaWorldFeature() const
{
    return worldInfo != nullptr && worldInfo->getWorldFeature() == EnumWorldFeature::BETA;
}

bool World::isPocketWorldFeature() const
{
    return worldInfo != nullptr && worldInfo->getWorldFeature() == EnumWorldFeature::POCKET;
}

bool World::isBetaTerrain() const
{
    return worldInfo != nullptr && worldInfo->func_46133_t() == EnumWorldType::BETA;
}

bool World::usesLegacyFeatureRules() const
{
    return isBetaWorldFeature() || isPocketWorldFeature();
}

int World::getWorldSizeBlocks()
{
    const EnumWorldSize size = worldInfo->getWorldSize();
    if (!enumWorldSizeIsFinite(size))
    {
        return 0;
    }
    const int blocks = enumWorldSizeBlocks(size);
    // Dimension -1 is the scaled-down Nether.
    if (worldProvider != nullptr && worldProvider->isHellWorld)
    {
        return size == EnumWorldSize::CONSOLE ? blocks / CONSOLE_HELL_SCALE : blocks;
    }
    return blocks;
}

bool World::isFiniteWorld()
{
    return worldInfo != nullptr && enumWorldSizeIsFinite(worldInfo->getWorldSize());
}

bool World::hasWorldFloor()
{
    if (!isFiniteWorld() || worldInfo == nullptr || worldProvider == nullptr)
    {
        return false;
    }
    return worldInfo->getWorldSize() != EnumWorldSize::POCKET && worldProvider->worldType != 1;
}

int World::getWorldMinBlock()
{
    if (!isFiniteWorld())
    {
        return WORLD_COORD_MIN;
    }
    return enumWorldSizeMinBlock(worldInfo->getWorldSize(), getWorldSizeBlocks());
}

int World::getWorldMaxBlock()
{
    if (!isFiniteWorld())
    {
        return WORLD_COORD_MAX;
    }
    return enumWorldSizeMaxBlock(worldInfo->getWorldSize(), getWorldSizeBlocks());
}

int World::getWorldCenterBlock()
{
    if (!isFiniteWorld())
    {
        return 0;
    }
    return getWorldMinBlock() + getWorldSizeBlocks() / 2;
}

int World::getWorldMinChunk()
{
    if (!isFiniteWorld())
    {
        return WORLD_COORD_MIN >> 4;
    }
    return getWorldMinBlock() >> 4;
}

int World::getWorldMaxChunk()
{
    if (!isFiniteWorld())
    {
        return WORLD_COORD_MAX >> 4;
    }
    return getWorldMaxBlock() >> 4;
}

bool World::isWithinWorldBounds(int i, int k)
{
    if (!isFiniteWorld())
    {
        return true;
    }
    return i >= getWorldMinBlock() && i < getWorldMaxBlock() && k >= getWorldMinBlock() && k < getWorldMaxBlock();
}

bool World::isWithinWorldChunkBounds(int i, int k)
{
    if (!isFiniteWorld())
    {
        return true;
    }
    return i >= getWorldMinChunk() && i < getWorldMaxChunk() && k >= getWorldMinChunk() && k < getWorldMaxChunk();
}

bool World::isIllusionBlock(int i, int k)
{
    if (!isFiniteWorld() || worldInfo == nullptr)
    {
        return false;
    }
    // Only the very outermost ring of a CONSOLE map is the visual shell that cannot be targeted, mined or built against.
    // Pocket maps have no illusion ring: every one of their blocks behaves normally.
    if (worldInfo->getWorldSize() != EnumWorldSize::CONSOLE)
    {
        return false;
    }
    const int minBlock = getWorldMinBlock();
    const int maxBlock = getWorldMaxBlock() - 1;
    return i == minBlock || i == maxBlock || k == minBlock || k == maxBlock;
}

bool World::isUnbreakableBedrock(int i, int j, int k)
{
    if (!isFiniteWorld() || worldInfo == nullptr || worldProvider == nullptr)
    {
        return false;
    }
    // This is a console-map rule only; pocket maps can still mine their shell.
    if (worldInfo->getWorldSize() != EnumWorldSize::CONSOLE)
    {
        return false;
    }
    if (getBlockId(i, j, k) != Block::bedrock->blockID)
    {
        return false;
    }
    if (worldProvider->isHellWorld)
    {
        // The first layer of the Nether ceiling is part of the map shell.
        return j == worldMaxY;
    }
    if (worldProvider->worldType == 0)
    {
        // The bottom layer of the Overworld.
        return j == 0;
    }
    return false;
}

void World::updateAllPlayersSleepingFlag()
{
    allPlayersSleeping = !playerEntities.empty();
    for (EntityPlayer* entityplayer : playerEntities)
    {
        if (entityplayer->isPlayerSleeping())
        {
            continue;
        }
        allPlayersSleeping = false;
        break;
    }
}

void World::wakeUpAllPlayers()
{
    allPlayersSleeping = false;
    for (EntityPlayer* entityplayer : playerEntities)
    {
        if (entityplayer->isPlayerSleeping())
        {
            entityplayer->wakeUpPlayer(false, false, true);
        }
    }
    stopPrecipitation();
}

bool World::isAllPlayersFullyAsleep()
{
    if (allPlayersSleeping && !multiplayerWorld)
    {
        for (EntityPlayer* entityplayer : playerEntities)
        {
            if (!entityplayer->isPlayerFullyAsleep())
            {
                return false;
            }
        }
        return true;
    }
    return false;
}

float World::getWeightedThunderStrength(float f)
{
    return (prevThunderingStrength + (thunderingStrength - prevThunderingStrength) * f) * getRainStrength(f);
}

float World::getRainStrength(float f)
{
    return prevRainingStrength + (rainingStrength - prevRainingStrength) * f;
}

void World::setRainStrength(float f)
{
    prevRainingStrength = f;
    rainingStrength = f;
}

bool World::getIsThundering()
{
    return (double)getWeightedThunderStrength(1.0f) > 0.9;
}

bool World::isRaining()
{
    return (double)getRainStrength(1.0f) > 0.2;
}

bool World::canLightningStrikeAt(int i, int j, int k)
{
    if (!isRaining())
    {
        return false;
    }
    if (!canBlockSeeTheSky(i, j, k))
    {
        return false;
    }
    if (getPrecipitationHeight(i, k) > j)
    {
        return false;
    }
    BiomeGenBase* biomegenbase = getWorldChunkManager()->getBiomeGenAt(i, k);
    if (biomegenbase->getEnableSnow())
    {
        return false;
    }
    return biomegenbase->canSpawnLightningBolt();
}

void World::setItemData(const std::string& s, WorldSavedData* worldsaveddata)
{
    mapStorage->setData(s, worldsaveddata);
}

WorldSavedData* World::loadItemData(const std::string& dataClass, const std::string& s)
{
    return mapStorage->loadData(dataClass.c_str(), s);
}

int World::getUniqueDataId(const std::string& s)
{
    return mapStorage->getUniqueDataId(s);
}

void World::playAuxSFX(int i, int j, int k, int l, int i1)
{
    playAuxSFXAtEntity(nullptr, i, j, k, l, i1);
}

void World::playAuxSFXAtEntity(EntityPlayer* entityplayer, int i, int j, int k, int l, int i1)
{
    for (int j1 = 0; j1 < static_cast<int>(worldAccesses.size()); j1++)
    {
        worldAccesses[j1]->playAuxSFX(entityplayer, i, j, k, l, i1);
    }
}

int World::getWorldHeight()
{
    return worldHeight;
}

Random* World::setRandomSeed(int i, int j, int k)
{
    std::int64_t l = (std::int64_t)i * 0x4f9939f508LL + (std::int64_t)j * 0x1ef1565bd5LL + getWorldInfo()->getRandomSeed() + (std::int64_t)k;
    rand->setSeed(l);
    return rand;
}

bool World::updatingLighting()
{
    return false;
}

void World::scheduleLightingUpdate(EnumSkyBlock enumskyblock, int i, int j, int k, int l, int i1, int j1)
{
    (void)enumskyblock;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    (void)i1;
    (void)j1;
}

SpawnListEntry* World::func_40474_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    std::vector<SpawnListEntry*>* list = getIChunkProvider()->func_40377_a(enumcreaturetype, i, j, k);
    if (list == nullptr || list->empty())
    {
        return nullptr;
    }
    std::vector<WeightedRandomChoice*> choices;
    choices.reserve(list->size());
    for (SpawnListEntry* spawnlistentry : *list)
    {
        choices.push_back(spawnlistentry);
    }
    return static_cast<SpawnListEntry*>(WeightedRandom::func_35733_a(*rand, choices));
}

ChunkPosition* World::func_40477_b(const std::string& s, int i, int j, int k)
{
    return getIChunkProvider()->func_40376_a(this, s, i, j, k);
}

double World::func_46068_G()
{
    return worldInfo->func_46133_t() != EnumWorldType::FLAT ? 63.0 : 0.0;
}

WorldChunkManager* World::getWorldChunkManager() const
{
    return worldProvider != nullptr ? worldProvider->worldChunkMgr : nullptr;
}

void World::setBiomeIds(int chunkX, int chunkZ, const std::uint8_t* ids, int count)
{
    WorldChunkManager* mgr = getWorldChunkManager();
    if (mgr != nullptr)
    {
        mgr->setBiomeIds(chunkX, chunkZ, ids, count);
    }
}

int World::getLoadedChunkCount() const
{
    const ChunkProviderClient* clientProvider = dynamic_cast<const ChunkProviderClient*>(chunkProvider);
    return clientProvider != nullptr ? clientProvider->loadedChunkCount() : -1;
}

BiomeGenBase* World::getBiomeCacheBiome(int x, int z) const
{
    WorldChunkManager* mgr = getWorldChunkManager();
    return mgr != nullptr ? mgr->getBiomeGenAt(x, z) : nullptr;
}

} // namespace RevisionEngine

