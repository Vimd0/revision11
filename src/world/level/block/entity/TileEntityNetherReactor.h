#pragma once

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class ItemStack;

// Nether reactor tile entity that runs the reaction.
class TileEntityNetherReactor : public TileEntity
{
public:
    static const int NUM_PIG_ZOMBIE_SLOTS = 3;

    TileEntityNetherReactor();

    void lightItUp(int x, int y, int z);
    void updateEntity() override;
    void readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    void buildDome(int x, int y, int z);
    void finishReactorRun();
    int getNumEnemiesPerLevel(int level);
    int getNumItemsPerLevel(int level);
    void spawnItems(int count);
    void spawnEnemy();
    void spawnItem();
    ItemStack* getSpawnItem();
    ItemStack* getLowOddsSpawnItem();
    bool checkLevelChange(int currentTime);
    int numOfFreeEnemySlots();
    void trySpawnPigZombies(int maxEnemies, int maxToSpawn);
    void tickGlowingRedstoneTransformation(int currentTime);
    void turnLayerToGlowingObsidian(int layer, int blockId);
    void turnGlowingObsidianLayerToObsidian(int layer);
    RevisionEngine::util::Vec3D* getSpawnPosition(float minDistance, float variableDistance, float offset);
    void buildHollowedVolume(int x, int y, int z, int expandWidth, int height, int wallBlockId, int clearBlockId);
    void buildFloorVolume(int x, int y, int z, int expandWidth, int height, int blockId);
    void buildCrookedRoofVolume(bool inverted, int x, int y, int z, int expandWidth, int height, int blockId);
    static bool isEdge(int x, int expandWidth, int z);
    void deteriorateDome(int x, int y, int z);
    void deteriorateCrookedRoofVolume(bool inverted, int x, int y, int z, int expandWidth, int height, int blockId);
    void deteriorateHollowedVolume(int x, int y, int z, int expandWidth, int height, int blockId);
    bool playersAreCloseBy();
    void killPigZombies();

    bool isInitialized;
    bool hasFinished;
    int progress;
    int curLevel;
    int finishedTicks;
};

} // namespace RevisionEngine
