#include "world/level/WorldInfo.h"

#include "world/entity/player/EntityPlayer.h"

#include <chrono>

namespace RevisionEngine
{

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

WorldInfo::WorldInfo(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    field_46134_b = EnumWorldType::DEFAULT;
    hardcore = false;
    randomSeed = nbttagcompound->getLong("RandomSeed");
    if (nbttagcompound->hasKey("generatorName"))
    {
        const std::string s = nbttagcompound->getString("generatorName");
        const EnumWorldType* type = func_46135_a(s);
        if (type != nullptr)
        {
            field_46134_b = *type;
        }
        else
        {
            field_46134_b = EnumWorldType::DEFAULT;
        }
    }
    if (nbttagcompound->hasKey("WorldSize"))
    {
        worldSize = worldSizeFromName(nbttagcompound->getString("WorldSize"));
    }
    if (nbttagcompound->hasKey("WorldFeature"))
    {
        worldFeature = enumWorldFeatureFromName(nbttagcompound->getString("WorldFeature"));
    }
    gameType = nbttagcompound->getInteger("GameType");
    if (nbttagcompound->hasKey("MapFeatures"))
    {
        mapFeaturesEnabled = nbttagcompound->getBoolean("MapFeatures");
    }
    else
    {
        mapFeaturesEnabled = true;
    }
    spawnX = nbttagcompound->getInteger("SpawnX");
    spawnY = nbttagcompound->getInteger("SpawnY");
    spawnZ = nbttagcompound->getInteger("SpawnZ");
    worldTime = nbttagcompound->getLong("Time");
    lastTimePlayed = nbttagcompound->getLong("LastPlayed");
    sizeOnDisk = nbttagcompound->getLong("SizeOnDisk");
    levelName = nbttagcompound->getString("LevelName");
    saveVersion = nbttagcompound->getInteger("version");
    rainTime = nbttagcompound->getInteger("rainTime");
    raining = nbttagcompound->getBoolean("raining");
    thunderTime = nbttagcompound->getInteger("thunderTime");
    thundering = nbttagcompound->getBoolean("thundering");
    hardcore = nbttagcompound->getBoolean("hardcore");
    allowCommands = nbttagcompound->getBoolean("allowCommands");
    giantDefeated = nbttagcompound->getBoolean("GiantDefeated");
    if (nbttagcompound->hasKey("GameRules"))
    {
        theGameRules.readGameRulesFromNBT(nbttagcompound->getCompoundTag("GameRules"));
    }
    if (nbttagcompound->hasKey("Player"))
    {
        playerTag = nbttagcompound->getCompoundTag("Player");
        dimension = playerTag->getInteger("Dimension");
    }
}

WorldInfo::WorldInfo(const WorldSettings& worldsettings, const std::string& s)
{
    field_46134_b = EnumWorldType::DEFAULT;
    hardcore = false;
    randomSeed = worldsettings.getSeed();
    gameType = worldsettings.getGameType();
    mapFeaturesEnabled = worldsettings.isMapFeaturesEnabled();
    levelName = s;
    hardcore = worldsettings.getHardcoreEnabled();
    allowCommands = worldsettings.areCommandsEnabled();
    field_46134_b = worldsettings.func_46107_e();
    worldSize = worldsettings.getWorldSize();
    worldFeature = worldsettings.getWorldFeature();
}

WorldInfo::WorldInfo(const WorldInfo& worldinfo)
{
    field_46134_b = EnumWorldType::DEFAULT;
    hardcore = false;
    randomSeed = worldinfo.randomSeed;
    field_46134_b = worldinfo.field_46134_b;
    worldSize = worldinfo.worldSize;
    worldFeature = worldinfo.worldFeature;
    gameType = worldinfo.gameType;
    mapFeaturesEnabled = worldinfo.mapFeaturesEnabled;
    spawnX = worldinfo.spawnX;
    spawnY = worldinfo.spawnY;
    spawnZ = worldinfo.spawnZ;
    worldTime = worldinfo.worldTime;
    lastTimePlayed = worldinfo.lastTimePlayed;
    sizeOnDisk = worldinfo.sizeOnDisk;
    playerTag = worldinfo.playerTag;
    dimension = worldinfo.dimension;
    levelName = worldinfo.levelName;
    saveVersion = worldinfo.saveVersion;
    rainTime = worldinfo.rainTime;
    raining = worldinfo.raining;
    thunderTime = worldinfo.thunderTime;
    thundering = worldinfo.thundering;
    hardcore = worldinfo.hardcore;
    allowCommands = worldinfo.allowCommands;
    giantDefeated = worldinfo.giantDefeated;
}

RevisionEngine::nbt::NBTTagCompound* WorldInfo::getNBTTagCompound()
{
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound = new RevisionEngine::nbt::NBTTagCompound();
    updateTagCompound(nbttagcompound, playerTag);
    return nbttagcompound;
}

RevisionEngine::nbt::NBTTagCompound* WorldInfo::getNBTTagCompoundWithPlayer(const std::vector<EntityPlayer*>& list)
{
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound = new RevisionEngine::nbt::NBTTagCompound();
    EntityPlayer* entityplayer = nullptr;
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = nullptr;
    if (!list.empty())
    {
        entityplayer = list[0];
    }
    if (entityplayer != nullptr)
    {
        nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
        entityplayer->writeToNBT(nbttagcompound1);
    }
    updateTagCompound(nbttagcompound, nbttagcompound1);
    return nbttagcompound;
}

void WorldInfo::updateTagCompound(RevisionEngine::nbt::NBTTagCompound* nbttagcompound, RevisionEngine::nbt::NBTTagCompound* nbttagcompound1)
{
    nbttagcompound->setLong("RandomSeed", randomSeed);
    nbttagcompound->setString("generatorName", enumWorldTypeName(field_46134_b));
    nbttagcompound->setString("WorldSize", enumWorldSizeName(worldSize));
    nbttagcompound->setString("WorldFeature", enumWorldFeatureName(worldFeature));
    nbttagcompound->setInteger("GameType", gameType);
    nbttagcompound->setBoolean("MapFeatures", mapFeaturesEnabled);
    nbttagcompound->setInteger("SpawnX", spawnX);
    nbttagcompound->setInteger("SpawnY", spawnY);
    nbttagcompound->setInteger("SpawnZ", spawnZ);
    nbttagcompound->setLong("Time", worldTime);
    nbttagcompound->setLong("SizeOnDisk", sizeOnDisk);
    nbttagcompound->setLong("LastPlayed", currentTimeMillis());
    nbttagcompound->setString("LevelName", levelName);
    nbttagcompound->setInteger("version", saveVersion);
    nbttagcompound->setInteger("rainTime", rainTime);
    nbttagcompound->setBoolean("raining", raining);
    nbttagcompound->setInteger("thunderTime", thunderTime);
    nbttagcompound->setBoolean("thundering", thundering);
    nbttagcompound->setBoolean("hardcore", hardcore);
    nbttagcompound->setBoolean("allowCommands", allowCommands);
    nbttagcompound->setBoolean("GiantDefeated", giantDefeated);
    nbttagcompound->setTag("GameRules", theGameRules.writeGameRulesToNBT());
    if (nbttagcompound1 != nullptr)
    {
        nbttagcompound->setCompoundTag("Player", nbttagcompound1);
    }
}

std::int64_t WorldInfo::getRandomSeed() const
{
    return randomSeed;
}

int WorldInfo::getSpawnX() const
{
    return spawnX;
}

int WorldInfo::getSpawnY() const
{
    return spawnY;
}

int WorldInfo::getSpawnZ() const
{
    return spawnZ;
}

std::int64_t WorldInfo::getWorldTime() const
{
    return worldTime;
}

std::int64_t WorldInfo::getSizeOnDisk() const
{
    return sizeOnDisk;
}

RevisionEngine::nbt::NBTTagCompound* WorldInfo::getPlayerNBTTagCompound() const
{
    return playerTag;
}

int WorldInfo::getDimension() const
{
    return dimension;
}

void WorldInfo::setSpawnX(int i)
{
    spawnX = i;
}

void WorldInfo::setSpawnY(int i)
{
    spawnY = i;
}

void WorldInfo::setSpawnZ(int i)
{
    spawnZ = i;
}

void WorldInfo::setWorldTime(std::int64_t l)
{
    worldTime = l;
}

void WorldInfo::setSizeOnDisk(std::int64_t l)
{
    sizeOnDisk = l;
}

void WorldInfo::setPlayerNBTTagCompound(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    playerTag = nbttagcompound;
}

void WorldInfo::setSpawn(int i, int j, int k)
{
    spawnX = i;
    spawnY = j;
    spawnZ = k;
}

std::string WorldInfo::getWorldName() const
{
    return levelName;
}

void WorldInfo::setWorldName(const std::string& s)
{
    levelName = s;
}

int WorldInfo::getSaveVersion() const
{
    return saveVersion;
}

void WorldInfo::setSaveVersion(int i)
{
    saveVersion = i;
}

std::int64_t WorldInfo::getLastTimePlayed() const
{
    return lastTimePlayed;
}

bool WorldInfo::getIsThundering() const
{
    return thundering;
}

void WorldInfo::setIsThundering(bool flag)
{
    thundering = flag;
}

int WorldInfo::getThunderTime() const
{
    return thunderTime;
}

void WorldInfo::setThunderTime(int i)
{
    thunderTime = i;
}

bool WorldInfo::getIsRaining() const
{
    return raining;
}

void WorldInfo::setIsRaining(bool flag)
{
    raining = flag;
}

int WorldInfo::getRainTime() const
{
    return rainTime;
}

void WorldInfo::setRainTime(int i)
{
    rainTime = i;
}

int WorldInfo::getGameType() const
{
    return gameType;
}

void WorldInfo::setGameType(int i)
{
    gameType = i;
}

bool WorldInfo::isMapFeaturesEnabled() const
{
    return mapFeaturesEnabled;
}

bool WorldInfo::isHardcoreModeEnabled() const
{
    return hardcore;
}

EnumWorldType WorldInfo::func_46133_t() const
{
    return field_46134_b;
}

EnumWorldSize WorldInfo::getWorldSize() const
{
    return worldSize;
}

EnumWorldFeature WorldInfo::getWorldFeature() const
{
    return worldFeature;
}

bool WorldInfo::isGiantDefeated() const
{
    return giantDefeated;
}

void WorldInfo::setGiantDefeated(bool flag)
{
    giantDefeated = flag;
}

bool WorldInfo::areCommandsAllowed() const
{
    return allowCommands;
}

void WorldInfo::setCommandsAllowed(bool flag)
{
    allowCommands = flag;
}

} // namespace RevisionEngine
