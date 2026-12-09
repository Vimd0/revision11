#pragma once

#include "network/command/GameRules.h"
#include "nbt/NBTTagCompound.h"
#include "world/level/EnumWorldFeature.h"
#include "world/level/EnumWorldType.h"
#include "world/level/WorldSettings.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;

class WorldInfo
{
public:
    WorldInfo(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    WorldInfo(const WorldSettings& worldsettings, const std::string& s);
    WorldInfo(const WorldInfo& worldinfo);

    RevisionEngine::nbt::NBTTagCompound* getNBTTagCompound();
    RevisionEngine::nbt::NBTTagCompound* getNBTTagCompoundWithPlayer(const std::vector<EntityPlayer*>& list);

    std::int64_t getRandomSeed() const;
    int getSpawnX() const;
    int getSpawnY() const;
    int getSpawnZ() const;
    std::int64_t getWorldTime() const;
    std::int64_t getSizeOnDisk() const;
    RevisionEngine::nbt::NBTTagCompound* getPlayerNBTTagCompound() const;
    int getDimension() const;

    void setSpawnX(int i);
    void setSpawnY(int i);
    void setSpawnZ(int i);
    void setWorldTime(std::int64_t l);
    void setSizeOnDisk(std::int64_t l);
    void setPlayerNBTTagCompound(RevisionEngine::nbt::NBTTagCompound* nbttagcompound);
    void setSpawn(int i, int j, int k);

    std::string getWorldName() const;
    void setWorldName(const std::string& s);

    int getSaveVersion() const;
    void setSaveVersion(int i);

    std::int64_t getLastTimePlayed() const;

    bool getIsThundering() const;
    void setIsThundering(bool flag);
    int getThunderTime() const;
    void setThunderTime(int i);

    bool getIsRaining() const;
    void setIsRaining(bool flag);
    int getRainTime() const;
    void setRainTime(int i);

    int getGameType() const;
    void setGameType(int i);
    bool isMapFeaturesEnabled() const;
    bool isHardcoreModeEnabled() const;
    EnumWorldType func_46133_t() const;
    EnumWorldSize getWorldSize() const;
    EnumWorldFeature getWorldFeature() const;
    bool areCommandsAllowed() const;
    void setCommandsAllowed(bool flag);

    bool isGiantDefeated() const;
    void setGiantDefeated(bool flag);

    // Game rules (1.5.2): persisted as the "GameRules" compound in level.dat.
    GameRules* getGameRules()
    {
        return &theGameRules;
    }

private:
    void updateTagCompound(RevisionEngine::nbt::NBTTagCompound* nbttagcompound, RevisionEngine::nbt::NBTTagCompound* nbttagcompound1);

    std::int64_t randomSeed = 0;
    EnumWorldType field_46134_b = EnumWorldType::DEFAULT;
    EnumWorldSize worldSize = EnumWorldSize::INFINITE;
    EnumWorldFeature worldFeature = EnumWorldFeature::DEFAULT;
    int spawnX = 0;
    int spawnY = 0;
    int spawnZ = 0;
    std::int64_t worldTime = 0;
    std::int64_t lastTimePlayed = 0;
    std::int64_t sizeOnDisk = 0;
    RevisionEngine::nbt::NBTTagCompound* playerTag = nullptr;
    int dimension = 0;
    std::string levelName;
    int saveVersion = 0;
    bool raining = false;
    int rainTime = 0;
    bool thundering = false;
    int thunderTime = 0;
    int gameType = 0;
    bool mapFeaturesEnabled = false;
    bool hardcore = false;
    bool allowCommands = false;
    bool giantDefeated = false;
    GameRules theGameRules;
};

} // namespace RevisionEngine
