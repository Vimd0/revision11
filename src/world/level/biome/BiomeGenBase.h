#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class IBlockAccess;
class World;
class BiomeDecorator;
class WorldGenTrees;
class WorldGenBigTree;
class WorldGenForest;
class WorldGenSwamp;
class WorldGenerator;
class SpawnListEntry;
class EnumCreatureType;

// Base biome: climate, blocks, spawn lists and decoration.
class BiomeGenBase
{
public:
    static std::array<BiomeGenBase*, 256> biomeList;

    static BiomeGenBase* ocean;
    static BiomeGenBase* plains;
    static BiomeGenBase* desert;
    static BiomeGenBase* extremeHills;
    static BiomeGenBase* forest;
    static BiomeGenBase* taiga;
    static BiomeGenBase* swampland;
    static BiomeGenBase* river;
    static BiomeGenBase* hell;
    static BiomeGenBase* sky;
    static BiomeGenBase* frozenOcean;
    static BiomeGenBase* frozenRiver;
    static BiomeGenBase* icePlains;
    static BiomeGenBase* iceMountains;
    static BiomeGenBase* mushroomIsland;
    static BiomeGenBase* mushroomIslandShore;
    static BiomeGenBase* field_46050_r;
    static BiomeGenBase* field_46049_s;
    static BiomeGenBase* field_46048_t;
    static BiomeGenBase* field_46047_u;
    static BiomeGenBase* field_46046_v;

    static void initializeBiomes();

    std::string biomeName;
    int color;
    std::int8_t topBlock;
    std::int8_t fillerBlock;
    int field_6502_q;
    float minHeight;
    float maxHeight;
    float temperature;
    float rainfall;
    int waterColorMultiplier;
    const int biomeID;
    BiomeDecorator* biomeDecorator;

    std::vector<SpawnListEntry*> spawnableMonsterList;
    std::vector<SpawnListEntry*> spawnableCreatureList;
    std::vector<SpawnListEntry*> spawnableWaterCreatureList;
    std::vector<SpawnListEntry*> spawnableCaveCreatureList;

    virtual int getSkyColorByTemp(float f) const;
    virtual int getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual int getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual WorldGenerator* getRandomWorldGenForTrees(RevisionEngine::util::Random& random);
    void func_35477_a(World* world, RevisionEngine::util::Random& random, int i, int j);
    bool getEnableSnow() const;
    void setSnowfallEnabled(bool enabled) { enableSnow = enabled; }
    void setRainfallEnabled(bool enabled) { enableRain = enabled; }
    bool canSpawnLightningBolt() const;
    float getSpawningChance() const;
    std::vector<SpawnListEntry*>& getSpawnableList(EnumCreatureType* enumcreaturetype);
    int getIntRainfall() const;
    int getIntTemperature() const;

protected:
    explicit BiomeGenBase(int i);
    virtual BiomeDecorator* createBiomeDecorator();

    WorldGenTrees* worldGenTrees;
    WorldGenBigTree* worldGenBigTree;
    WorldGenForest* worldGenForest;
    WorldGenSwamp* worldGenSwamp;

private:
    BiomeGenBase* setTemperatureRainfall(float f, float f1);
    BiomeGenBase* setMinMaxHeight(float f, float f1);
    BiomeGenBase* setDisableRain();
    BiomeGenBase* setBiomeName(const std::string& s);
    BiomeGenBase* func_4124_a(int i);
    BiomeGenBase* setColor(int i);

    bool enableSnow;
    bool enableRain;
};

} // namespace RevisionEngine
