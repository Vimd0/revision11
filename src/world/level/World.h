#pragma once

#include "world/level/IBlockAccess.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/EnumSkyBlock.h"

#include <array>
#include <cstdint>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
class MovingObjectPosition;
class Random;
class Vec3D;
}

namespace RevisionEngine
{

class Block;
class Chunk;
class ChunkCache;
class ChunkPosition;
class Entity;
class EntityPlayer;
class EnumCreatureType;
class Explosion;
class IChunkProvider;
class IProgressUpdate;
class IWorldAccess;
class MapStorage;
class ISaveHandler;
class Material;
class NextTickListEntry;
class PathEntity;
class PathFinder;
class SpawnListEntry;
class TileEntity;
class WorldChunkManager;
class BiomeGenBase;
class WorldInfo;
class WorldProvider;
class WorldSettings;
class WorldSavedData;

// Orders scheduled ticks by due time.
struct NextTickEntryTreeOrder
{
    bool operator()(const NextTickListEntry* a, const NextTickListEntry* b) const;
};

// Hashes scheduled tick pointers.
struct NextTickEntryPtrHash
{
    std::size_t operator()(const NextTickListEntry* entry) const;
};

// Compares scheduled tick pointers.
struct NextTickEntryPtrEqual
{
    bool operator()(const NextTickListEntry* a, const NextTickListEntry* b) const;
};

// Hashes chunk coordinates for unordered maps.
struct ChunkCoordIntPairHash
{
    std::size_t operator()(const ChunkCoordIntPair& chunkcoordintpair) const;
};

// The block world: chunks, entities, lighting, weather and saving.
class World : public IBlockAccess
{
public:
    int heightShift;
    int xShift;
    int worldHeight;
    int worldMaxY;
    int seaLevel;
    bool scheduledUpdatesAreImmediate;
    std::vector<Entity*> loadedEntityList;
    std::vector<TileEntity*> loadedTileEntityList;
    std::vector<EntityPlayer*> playerEntities;
    std::vector<Entity*> weatherEffects;
    int skylightSubtracted;
    int lightningFlash;
    bool editingBlocks;
    int difficultySetting;
    RevisionEngine::util::Random* rand;
    bool isNewWorld;
    WorldInfo* worldInfo;
    WorldProvider* const worldProvider;
    bool findingSpawnPoint;
    MapStorage* mapStorage;
    bool multiplayerWorld;
    bool nightMode = false;
    IChunkProvider* chunkProvider;

    World(ISaveHandler* isavehandler, const std::string& s, WorldProvider* worldprovider, WorldSettings* worldsettings);
    World(World* world, WorldProvider* worldprovider);
    World(ISaveHandler* isavehandler, const std::string& s, WorldSettings* worldsettings);
    World(ISaveHandler* isavehandler, const std::string& s, WorldSettings* worldsettings, WorldProvider* worldprovider);
    virtual ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    WorldChunkManager* getWorldChunkManager() override;

    ChunkCoordinates* getEntrancePortalLocation();
    virtual void setSpawnLocation();
    int getFirstUncoveredBlock(int i, int j);
    void emptyMethod1();
    void spawnPlayerWithLoadedChunks(EntityPlayer* entityplayer);
    void saveWorld(bool flag, IProgressUpdate* iprogressupdate);
    bool quickSaveWorld(int i);

    void setLevelSaving(bool flag)
    {
        canNotSave = flag;
    }

    int getBlockId(int i, int j, int k) override;
    bool isAirBlock(int i, int j, int k) override;
    bool doesBlockHaveSolidTopSurface(int i, int j, int k);
    bool blockExists(int i, int j, int k);
    bool isChunkLoaded(int i, int j);
    bool doChunksNearChunkExist(int i, int j, int k, int l);
    bool checkChunksExist(int i, int j, int k, int l, int i1, int j1);
    Chunk* getChunkFromBlockCoords(int i, int j);
    Chunk* getChunkFromChunkCoords(int i, int j);
    virtual bool setBlockAndMetadata(int i, int j, int k, int l, int i1);
    virtual bool setBlock(int i, int j, int k, int l);
    Material* getBlockMaterial(int i, int j, int k) override;
    bool isLiquidBlock(int i, int j, int k);
    int getBlockMetadata(int i, int j, int k) override;
    void setBlockMetadataWithNotify(int i, int j, int k, int l);
    virtual bool setBlockMetadata(int i, int j, int k, int l);
    bool setBlockWithNotify(int i, int j, int k, int l);
    bool setBlockAndMetadataWithNotify(int i, int j, int k, int l, int i1);
    void markBlockNeedsUpdate(int i, int j, int k);
    void markBlocksDirtyVertical(int i, int j, int k, int l);
    void markBlockAsNeedsUpdate(int i, int j, int k);
    void markBlocksDirty(int i, int j, int k, int l, int i1, int j1);
    void notifyBlocksOfNeighborChange(int i, int j, int k, int l);
    bool canBlockSeeTheSky(int i, int j, int k);
    int getFullBlockLightValue(int i, int j, int k);
    int getBlockLightValue(int i, int j, int k);
    int getBlockLightValue_do(int i, int j, int k, bool flag);
    int getHeightValue(int i, int j);
    int getSkyBlockTypeBrightness(EnumSkyBlock enumskyblock, int i, int j, int k);
    int getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k);
    void setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l);
    int getLightBrightnessForSkyBlocks(int i, int j, int k, int l) override;
    float getBrightness(int i, int j, int k, int l) override;
    float getLightBrightness(int i, int j, int k) override;
    bool isDaytime();
    void setNightMode(bool flag);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocks(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocks(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1, bool hitOutsideBounds);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocks_do(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1, bool flag);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocks_do_do(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1, bool flag, bool flag1, bool skipIllusion = false, bool hitOutsideBounds = false);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1);
    RevisionEngine::util::MovingObjectPosition* rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1, bool includeLiquid);

    void playSoundAtEntity(Entity* entity, const std::string& s, float f, float f1);
    void playSoundEffect(double d, double d1, double d2, const std::string& s, float f, float f1);
    void playRecord(const std::string& s, const std::string& displayName, int i, int j, int k);
    void spawnParticle(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5);
    void spawnFootprint(double d, double d1, double d2, float yaw, float alpha);
    bool addWeatherEffect(Entity* entity);
    virtual bool spawnEntityInWorld(Entity* entity);
    virtual void setEntityDead(Entity* entity);
    void addWorldAccess(IWorldAccess* iworldaccess);
    void removeWorldAccess(IWorldAccess* iworldaccess);
    std::vector<RevisionEngine::util::AxisAlignedBB*>& getCollidingBoundingBoxes(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb);

    int calculateSkylightSubtracted(float f);
    float func_35464_b(float f);
    RevisionEngine::util::Vec3D* getSkyColor(Entity* entity, float f);
    float getCelestialAngle(float f);
    int func_40475_d(float f);
    float getCelestialAngleRadians(float f);
    RevisionEngine::util::Vec3D* drawClouds(float f);
    RevisionEngine::util::Vec3D* getFogColor(float f);
    int getPrecipitationHeight(int i, int j);
    int getTopSolidOrLiquidBlock(int i, int j);
    float getStarBrightness(float f);
    virtual void scheduleBlockUpdate(int i, int j, int k, int l, int i1);
    void func_41083_e(int i, int j, int k, int l, int i1);
    void updateEntities();
    void addTileEntity(const std::vector<TileEntity*>& collection);
    void updateEntity(Entity* entity);
    void updateEntityWithOptionalForce(Entity* entity, bool flag);
    bool checkIfAABBIsClear(RevisionEngine::util::AxisAlignedBB* axisalignedbb);
    bool getIsAnyLiquid(RevisionEngine::util::AxisAlignedBB* axisalignedbb);
    bool isBoundingBoxBurning(RevisionEngine::util::AxisAlignedBB* axisalignedbb);
    bool handleMaterialAcceleration(RevisionEngine::util::AxisAlignedBB* axisalignedbb, Material* material, Entity* entity);
    bool isMaterialInBB(RevisionEngine::util::AxisAlignedBB* axisalignedbb, Material* material);
    bool isAABBInMaterial(RevisionEngine::util::AxisAlignedBB* axisalignedbb, Material* material);
    float func_675_a(RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::AxisAlignedBB* axisalignedbb);
    void onBlockHit(EntityPlayer* entityplayer, int i, int j, int k, int l);
    std::string getDebugLoadedEntities();
    std::string func_21119_g();
    TileEntity* getBlockTileEntity(int i, int j, int k) override;
    void setBlockTileEntity(int i, int j, int k, TileEntity* tileentity);
    void removeBlockTileEntity(int i, int j, int k);
    void markEntityForDespawn(TileEntity* tileentity);
    bool isBlockOpaqueCube(int i, int j, int k) override;
    bool isBlockNormalCube(int i, int j, int k) override;
    bool func_41082_b(int i, int j, int k, bool flag);
    void saveWorldIndirectly(IProgressUpdate* iprogressupdate);
    void calculateInitialSkylight();
    void setAllowedMobSpawns(bool flag, bool flag1);
    bool isTickingEnabled() const { return tickingEnabled; }
    void setTickingEnabled(bool enabled) { tickingEnabled = enabled; }
    virtual void tick();
    bool func_40471_p(int i, int j, int k);
    bool func_40481_q(int i, int j, int k);
    bool isBlockHydrated(int i, int j, int k, bool flag);
    bool canSnowAt(int i, int j, int k);
    bool isPrecipitationColdAt(int i, int j, int k);
    void updateAllLightTypes(int i, int j, int k);
    void updateLightByType(EnumSkyBlock enumskyblock, int i, int j, int k);
    virtual bool tickUpdates(bool flag);
    std::vector<NextTickListEntry*>* func_41081_a(Chunk* chunk, bool flag);
    void randomDisplayUpdates(int i, int j, int k);
    std::vector<Entity*>& getEntitiesWithinAABBExcludingEntity(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb);

    // Java World.getEntitiesWithinAABB(Class, AxisAlignedBB) - class-filtered query.
    template <typename T>
    std::vector<Entity*>& getEntitiesWithinAABB(RevisionEngine::util::AxisAlignedBB* axisalignedbb)
    {
        std::vector<Entity*>& list = getEntitiesWithinAABBExcludingEntity(nullptr, axisalignedbb);
        int write = 0;
        for (int read = 0; read < static_cast<int>(list.size()); read++)
        {
            Entity* entity = list[read];
            if (dynamic_cast<T*>(entity) != nullptr)
            {
                list[write++] = entity;
            }
        }
        list.resize(write);
        return list;
    }

    std::vector<Entity*>& getLoadedEntityList();
    void updateTileEntityChunkAndDoNothing(int i, int j, int k, TileEntity* tileentity);
    void addLoadedEntities(const std::vector<Entity*>& list);
    void unloadEntities(const std::vector<Entity*>& list);
    void takePicture(class EntityCamera* camera);
    void registerTileEntity(TileEntity* tileentity);
    void dropOldChunks();
    bool canBlockBePlacedAt(int i, int j, int k, int l, bool flag, int i1);
    bool isBlockProvidingPowerTo(int i, int j, int k, int l);
    bool isBlockGettingPowered(int i, int j, int k);
    bool isBlockIndirectlyProvidingPowerTo(int i, int j, int k, int l);
    bool isBlockIndirectlyGettingPowered(int i, int j, int k);
    EntityPlayer* getClosestPlayerToEntity(Entity* entity, double d);
    EntityPlayer* getClosestPlayer(double d, double d1, double d2, double d3);
    EntityPlayer* getClosestVulnerablePlayerToEntity(Entity* entity, double d);
    EntityPlayer* getClosestVulnerablePlayer(double d, double d1, double d2, double d3);
    Explosion* createExplosion(Entity* entity, double d, double d1, double d2, float f);
    Explosion* newExplosion(Entity* entity, double d, double d1, double d2, float f, bool flag);
    PathEntity* getPathToEntity(Entity* entity, Entity* entity1, float f);
    PathEntity* getEntityPathToXYZ(Entity* entity, int i, int j, int k, float f);
    virtual void setChunkData(int i, int j, int k, int l, int i1, int j1, std::uint8_t* abyte0);
    WorldChunkManager* getWorldChunkManager() const;
    void setBiomeIds(int chunkX, int chunkZ, const std::uint8_t* ids, int count);
    virtual void sendQuittingDisconnectingPacket();
    void checkSessionLock();
    void setWorldTime(std::int64_t l);
    std::int64_t getWorldSeed();
    std::int64_t getWorldTime();
    ChunkCoordinates getSpawnPoint();
    void setSpawnPoint(const ChunkCoordinates& chunkcoordinates);
    void joinEntityInSurroundings(Entity* entity);
    bool canMineBlock(EntityPlayer* entityplayer, int i, int j, int k);
    void setEntityState(Entity* entity, std::int8_t byte0);
    void updateEntityList();
    IChunkProvider* getIChunkProvider();
    void playNoteAt(int i, int j, int k, int l, int i1);
    ISaveHandler* getSaveHandler();
    WorldInfo* getWorldInfo();
    bool isBetaWorldFeature() const;
    bool isPocketWorldFeature() const;
    bool isBetaTerrain() const;
    bool usesLegacyFeatureRules() const;
    int getWorldSizeBlocks();
    bool isFiniteWorld();
    bool hasWorldFloor();
    int getWorldMinBlock();
    int getWorldMaxBlock();
    int getWorldCenterBlock();
    int getWorldMinChunk();
    int getWorldMaxChunk();
    bool isWithinWorldBounds(int i, int k);
    bool isWithinWorldChunkBounds(int i, int k);
    bool isIllusionBlock(int i, int k);
    bool isUnbreakableBedrock(int i, int j, int k);
    void updateAllPlayersSleepingFlag();
    bool isAllPlayersFullyAsleep();
    float getWeightedThunderStrength(float f);
    float getRainStrength(float f);
    void setRainStrength(float f);
    bool getIsThundering();
    bool isRaining();
    bool canLightningStrikeAt(int i, int j, int k);
    void setItemData(const std::string& s, class WorldSavedData* worldsaveddata);
    class WorldSavedData* loadItemData(const std::string& dataClass, const std::string& s);
    int getUniqueDataId(const std::string& s);
    void playAuxSFX(int i, int j, int k, int l, int i1);
    void playAuxSFXAtEntity(EntityPlayer* entityplayer, int i, int j, int k, int l, int i1);
    int getWorldHeight() override;
    RevisionEngine::util::Random* setRandomSeed(int i, int j, int k);
    bool updatingLighting();
    void scheduleLightingUpdate(EnumSkyBlock enumskyblock, int i, int j, int k, int l, int i1, int j1);
    SpawnListEntry* func_40474_a(EnumCreatureType* enumcreaturetype, int i, int j, int k);
    ChunkPosition* func_40477_b(const std::string& s, int i, int j, int k);
    double func_46068_G();

protected:
    virtual IChunkProvider* getChunkProvider();
    void getInitialSpawnLocation();
    void createBonusChest();
    void notifyBlockChange(int i, int j, int k, int l);
    virtual void obtainEntitySkin(Entity* entity);
    virtual void releaseEntitySkin(Entity* entity);
    virtual void updateWeather();
    virtual void updateBlocksAndPlayCaveSounds();
    void wakeUpAllPlayers();

    int updateLCG;
    const int DIST_HASH_MAGIC;
    float prevRainingStrength;
    float rainingStrength;
    float prevThunderingStrength;
    float thunderingStrength;
    int lastLightningBolt;
    std::int64_t lockTimestamp;
    int autosavePeriod;
    int saveTimer = 0;
    bool canNotSave = false;
    std::vector<IWorldAccess*> worldAccesses;
    ISaveHandler* const saveHandler;
    bool spawnHostileMobs;
    bool tickingEnabled = true;
    bool spawnPeacefulMobs;

private:
    void saveLevel();
    void calculateInitialWeather();
    void stopPrecipitation();
    int computeSkyLightValue(int i, int j, int k, int l, int i1, int j1);
    int computeBlockLightValue(int i, int j, int k, int l, int i1, int j1);
    void notifyBlockOfNeighborChange(int i, int j, int k, int l);
    bool chunkExists(int i, int j);

    std::vector<Entity*> unloadedEntityList;
    std::set<NextTickListEntry*, NextTickEntryTreeOrder> scheduledTickTreeSet;
    std::unordered_set<NextTickListEntry*, NextTickEntryPtrHash, NextTickEntryPtrEqual> scheduledTickSet;
    std::vector<TileEntity*> addedTileEntityList;
    std::vector<TileEntity*> entityRemoval;
    std::int64_t cloudColour;
    bool allPlayersSleeping;
    std::vector<RevisionEngine::util::AxisAlignedBB*> collidingBoundingBoxes;
    bool scanningTileEntities;
    std::unordered_set<ChunkCoordIntPair, ChunkCoordIntPairHash> positionsToUpdate;
    int soundCounter;
    std::array<int, 32768> lightUpdateBlockList;
    std::vector<Entity*> entitiesWithinAABBExcludingEntity;

    // Entity queued for removal after the current tick.
    struct PendingEntityDelete
    {
        Entity* entity;
        int tick;
    };

    std::vector<PendingEntityDelete> pendingEntityDeletions;
    std::unordered_set<Entity*> pendingDeleteSet;
    int tickCounter = 0;
    std::unordered_set<TileEntity*> ownedTileEntities;

    void sweepPendingEntityDeletions();
    void scheduleEntityDeletion(Entity* entity);
};

} // namespace RevisionEngine
