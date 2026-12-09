#include "world/level/biome/BiomeGenBase.h"

#include <cmath>
#include <stdexcept>

#include "world/level/biome/BiomeDecorator.h"
#include "world/level/biome/BiomeGenBeach.h"
#include "world/level/biome/BiomeGenDesert.h"
#include "world/level/biome/BiomeGenEnd.h"
#include "world/level/biome/BiomeGenForest.h"
#include "world/level/biome/BiomeGenHell.h"
#include "world/level/biome/BiomeGenHills.h"
#include "world/level/biome/BiomeGenMushroomIsland.h"
#include "world/level/biome/BiomeGenOcean.h"
#include "world/level/biome/BiomeGenPlains.h"
#include "world/level/biome/BiomeGenRiver.h"
#include "world/level/biome/BiomeGenSnow.h"
#include "world/level/biome/BiomeGenSwamp.h"
#include "world/level/biome/BiomeGenTaiga.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockMycelium.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/IBlockAccess.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/levelgen/feature/WorldGenBigTree.h"
#include "world/level/levelgen/feature/WorldGenForest.h"
#include "world/level/levelgen/feature/WorldGenSwamp.h"
#include "world/level/levelgen/feature/WorldGenTrees.h"
#include "world/level/ColorizerFoliage.h"
#include "world/level/ColorizerGrass.h"
#include "util/Random.h"

namespace RevisionEngine
{

namespace
{

int hsbToRgb(float hue, float saturation, float brightness)
{
    int r = 0;
    int g = 0;
    int b = 0;
    if (saturation == 0.0f)
    {
        r = g = b = static_cast<int>(brightness * 255.0f + 0.5f);
    }
    else
    {
        const float h = (hue - static_cast<float>(std::floor(hue))) * 6.0f;
        const float f = h - static_cast<float>(std::floor(h));
        const float p = brightness * (1.0f - saturation);
        const float q = brightness * (1.0f - saturation * f);
        const float t = brightness * (1.0f - (saturation * (1.0f - f)));
        switch (static_cast<int>(h))
    {
        case 0:
            r = static_cast<int>(brightness * 255.0f + 0.5f);
            g = static_cast<int>(t * 255.0f + 0.5f);
            b = static_cast<int>(p * 255.0f + 0.5f);
            break;
        case 1:
            r = static_cast<int>(q * 255.0f + 0.5f);
            g = static_cast<int>(brightness * 255.0f + 0.5f);
            b = static_cast<int>(p * 255.0f + 0.5f);
            break;
        case 2:
            r = static_cast<int>(p * 255.0f + 0.5f);
            g = static_cast<int>(brightness * 255.0f + 0.5f);
            b = static_cast<int>(t * 255.0f + 0.5f);
            break;
        case 3:
            r = static_cast<int>(p * 255.0f + 0.5f);
            g = static_cast<int>(q * 255.0f + 0.5f);
            b = static_cast<int>(brightness * 255.0f + 0.5f);
            break;
        case 4:
            r = static_cast<int>(t * 255.0f + 0.5f);
            g = static_cast<int>(p * 255.0f + 0.5f);
            b = static_cast<int>(brightness * 255.0f + 0.5f);
            break;
        case 5:
            r = static_cast<int>(brightness * 255.0f + 0.5f);
            g = static_cast<int>(p * 255.0f + 0.5f);
            b = static_cast<int>(q * 255.0f + 0.5f);
            break;
        }
    }
    return static_cast<int>(0xff000000U | (static_cast<unsigned>(r) << 16) | (static_cast<unsigned>(g) << 8) | static_cast<unsigned>(b));
}

} // namespace

std::array<BiomeGenBase*, 256> BiomeGenBase::biomeList{};

BiomeGenBase* BiomeGenBase::ocean = nullptr;
BiomeGenBase* BiomeGenBase::plains = nullptr;
BiomeGenBase* BiomeGenBase::desert = nullptr;
BiomeGenBase* BiomeGenBase::extremeHills = nullptr;
BiomeGenBase* BiomeGenBase::forest = nullptr;
BiomeGenBase* BiomeGenBase::taiga = nullptr;
BiomeGenBase* BiomeGenBase::swampland = nullptr;
BiomeGenBase* BiomeGenBase::river = nullptr;
BiomeGenBase* BiomeGenBase::hell = nullptr;
BiomeGenBase* BiomeGenBase::sky = nullptr;
BiomeGenBase* BiomeGenBase::frozenOcean = nullptr;
BiomeGenBase* BiomeGenBase::frozenRiver = nullptr;
BiomeGenBase* BiomeGenBase::icePlains = nullptr;
BiomeGenBase* BiomeGenBase::iceMountains = nullptr;
BiomeGenBase* BiomeGenBase::mushroomIsland = nullptr;
BiomeGenBase* BiomeGenBase::mushroomIslandShore = nullptr;
BiomeGenBase* BiomeGenBase::field_46050_r = nullptr;
BiomeGenBase* BiomeGenBase::field_46049_s = nullptr;
BiomeGenBase* BiomeGenBase::field_46048_t = nullptr;
BiomeGenBase* BiomeGenBase::field_46047_u = nullptr;
BiomeGenBase* BiomeGenBase::field_46046_v = nullptr;

void BiomeGenBase::initializeBiomes()
{
    static bool initialized = false;
    if (initialized)
    {
        return;
    }
    initialized = true;

    ocean = (new BiomeGenOcean(0))->setColor(112)->setBiomeName("Ocean")->setMinMaxHeight(-1.0f, 0.4f);
    plains = (new BiomeGenPlains(1))->setColor(0x8db360)->setBiomeName("Plains")->setTemperatureRainfall(0.8f, 0.4f);
    desert = (new BiomeGenDesert(2))->setColor(0xfa9418)->setBiomeName("Desert")->setDisableRain()->setTemperatureRainfall(2.0f, 0.0f)->setMinMaxHeight(0.1f, 0.2f);
    extremeHills = (new BiomeGenHills(3))->setColor(0x606060)->setBiomeName("Extreme Hills")->setMinMaxHeight(0.2f, 1.3f)->setTemperatureRainfall(0.2f, 0.3f);
    forest = (new BiomeGenForest(4))->setColor(0x56621)->setBiomeName("Forest")->func_4124_a(0x4eba31)->setTemperatureRainfall(0.7f, 0.8f);
    taiga = (new BiomeGenTaiga(5))->setColor(0xb6659)->setBiomeName("Taiga")->func_4124_a(0x4eba31)->setTemperatureRainfall(0.05f, 0.8f)->setMinMaxHeight(0.1f, 0.4f);
    swampland = (new BiomeGenSwamp(6))->setColor(0x7f9b2)->setBiomeName("Swampland")->func_4124_a(0x8baf48)->setMinMaxHeight(-0.2f, 0.1f)->setTemperatureRainfall(0.8f, 0.9f);
    river = (new BiomeGenRiver(7))->setColor(255)->setBiomeName("River")->setMinMaxHeight(-0.5f, 0.0f);
    hell = (new BiomeGenHell(8))->setColor(0xff0000)->setBiomeName("Hell")->setDisableRain()->setTemperatureRainfall(2.0f, 0.0f);
    sky = (new BiomeGenEnd(9))->setColor(0x8080ff)->setBiomeName("Sky")->setDisableRain();
    frozenOcean = (new BiomeGenOcean(10))->setColor(0x9090a0)->setBiomeName("FrozenOcean")->setMinMaxHeight(-1.0f, 0.5f)->setTemperatureRainfall(0.0f, 0.5f);
    frozenRiver = (new BiomeGenRiver(11))->setColor(0xa0a0ff)->setBiomeName("FrozenRiver")->setMinMaxHeight(-0.5f, 0.0f)->setTemperatureRainfall(0.0f, 0.5f);
    icePlains = (new BiomeGenSnow(12))->setColor(0xffffff)->setBiomeName("Ice Plains")->setTemperatureRainfall(0.0f, 0.5f);
    iceMountains = (new BiomeGenSnow(13))->setColor(0xa0a0a0)->setBiomeName("Ice Mountains")->setMinMaxHeight(0.2f, 1.2f)->setTemperatureRainfall(0.0f, 0.5f);
    mushroomIsland = (new BiomeGenMushroomIsland(14))->setColor(0xff00ff)->setBiomeName("MushroomIsland")->setTemperatureRainfall(0.9f, 1.0f)->setMinMaxHeight(0.2f, 1.0f);
    mushroomIslandShore = (new BiomeGenMushroomIsland(15))->setColor(0xa000ff)->setBiomeName("MushroomIslandShore")->setTemperatureRainfall(0.9f, 1.0f)->setMinMaxHeight(-1.0f, 0.1f);
    field_46050_r = (new BiomeGenBeach(16))->setColor(0xfade55)->setBiomeName("Beach")->setTemperatureRainfall(0.8f, 0.4f)->setMinMaxHeight(0.0f, 0.1f);
    field_46049_s = (new BiomeGenDesert(17))->setColor(0xd25f12)->setBiomeName("DesertHills")->setDisableRain()->setTemperatureRainfall(2.0f, 0.0f)->setMinMaxHeight(0.2f, 0.7f);
    field_46048_t = (new BiomeGenForest(18))->setColor(0x22551c)->setBiomeName("ForestHills")->func_4124_a(0x4eba31)->setTemperatureRainfall(0.7f, 0.8f)->setMinMaxHeight(0.2f, 0.6f);
    field_46047_u = (new BiomeGenTaiga(19))->setColor(0x163933)->setBiomeName("TaigaHills")->func_4124_a(0x4eba31)->setTemperatureRainfall(0.05f, 0.8f)->setMinMaxHeight(0.2f, 0.7f);
    field_46046_v = (new BiomeGenHills(20))->setColor(0x72789a)->setBiomeName("Extreme Hills Edge")->setMinMaxHeight(0.2f, 0.8f)->setTemperatureRainfall(0.2f, 0.3f);
}

BiomeGenBase::BiomeGenBase(int i) : biomeID(i)
{
    topBlock = static_cast<std::int8_t>(Block::grass->blockID);
    fillerBlock = static_cast<std::int8_t>(Block::dirt->blockID);
    field_6502_q = 0x4ee031;
    minHeight = 0.1f;
    maxHeight = 0.3f;
    temperature = 0.5f;
    rainfall = 0.5f;
    waterColorMultiplier = 0xffffff;
    enableRain = true;
    enableSnow = false;
    worldGenTrees = new WorldGenTrees(false);
    worldGenBigTree = new WorldGenBigTree(false);
    worldGenForest = new WorldGenForest(false);
    worldGenSwamp = new WorldGenSwamp();
    biomeList[static_cast<std::size_t>(i)] = this;
    biomeDecorator = createBiomeDecorator();
    spawnableMonsterList.push_back(new SpawnListEntry("Spider", 10, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("Zombie", 10, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("Skeleton", 10, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("Creeper", 10, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("Slime", 10, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("Enderman", 1, 1, 4));
    spawnableCreatureList.push_back(new SpawnListEntry("Sheep", 12, 4, 4));
    spawnableCreatureList.push_back(new SpawnListEntry("Pig", 10, 4, 4));
    spawnableCreatureList.push_back(new SpawnListEntry("Chicken", 10, 4, 4));
    spawnableCreatureList.push_back(new SpawnListEntry("Cow", 8, 4, 4));
    spawnableWaterCreatureList.push_back(new SpawnListEntry("Squid", 10, 4, 4));
}

BiomeDecorator* BiomeGenBase::createBiomeDecorator()
{
    return new BiomeDecorator(this);
}

WorldGenerator* BiomeGenBase::getRandomWorldGenForTrees(RevisionEngine::util::Random& random)
{
    if (random.nextInt(10) == 0)
    {
        return worldGenBigTree;
    }
    else
    {
        return worldGenTrees;
    }
}

void BiomeGenBase::func_35477_a(World* world, RevisionEngine::util::Random& random, int i, int j)
{
    biomeDecorator->decorate(world, random, i, j);
}

int BiomeGenBase::getSkyColorByTemp(float f) const
{
    f /= 3.0f;
    if (f < -1.0f)
    {
        f = -1.0f;
    }
    if (f > 1.0f)
    {
        f = 1.0f;
    }
    return hsbToRgb(0.6222222f - f * 0.05f, 0.5f + f * 0.1f, 1.0f);
}

int BiomeGenBase::getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    double d = iblockaccess->getWorldChunkManager()->getTemperature(i, j, k);
    double d1 = iblockaccess->getWorldChunkManager()->getRainfall(i, k);
    return RevisionEngine::util::ColorizerGrass::getGrassColor(d, d1);
}

int BiomeGenBase::getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    double d = iblockaccess->getWorldChunkManager()->getTemperature(i, j, k);
    double d1 = iblockaccess->getWorldChunkManager()->getRainfall(i, k);
    return RevisionEngine::util::ColorizerFoliage::getFoliageColor(d, d1);
}

bool BiomeGenBase::getEnableSnow() const
{
    return enableSnow;
}

bool BiomeGenBase::canSpawnLightningBolt() const
{
    if (enableSnow)
    {
        return false;
    }
    return enableRain;
}

float BiomeGenBase::getSpawningChance() const
{
    return 0.1f;
}

std::vector<SpawnListEntry*>& BiomeGenBase::getSpawnableList(EnumCreatureType* enumcreaturetype)
{
    if (enumcreaturetype == EnumCreatureType::monster)
    {
        return spawnableMonsterList;
    }
    if (enumcreaturetype == EnumCreatureType::creature)
    {
        return spawnableCreatureList;
    }
    if (enumcreaturetype == EnumCreatureType::waterCreature)
    {
        return spawnableWaterCreatureList;
    }
    return spawnableCaveCreatureList;
}

int BiomeGenBase::getIntRainfall() const
{
    return static_cast<int>(rainfall * 65536.0f);
}

int BiomeGenBase::getIntTemperature() const
{
    return static_cast<int>(temperature * 65536.0f);
}

BiomeGenBase* BiomeGenBase::setTemperatureRainfall(float f, float f1)
{
    if (f > 0.1f && f < 0.2f)
    {
        throw std::invalid_argument("Please avoid temperatures in the range 0.1 - 0.2 because of snow");
    }
    temperature = f;
    rainfall = f1;
    return this;
}

BiomeGenBase* BiomeGenBase::setMinMaxHeight(float f, float f1)
{
    minHeight = f;
    maxHeight = f1;
    return this;
}

BiomeGenBase* BiomeGenBase::setDisableRain()
{
    enableRain = false;
    return this;
}

BiomeGenBase* BiomeGenBase::setBiomeName(const std::string& s)
{
    biomeName = s;
    return this;
}

BiomeGenBase* BiomeGenBase::func_4124_a(int i)
{
    field_6502_q = i;
    return this;
}

BiomeGenBase* BiomeGenBase::setColor(int i)
{
    color = i;
    return this;
}

} // namespace RevisionEngine
