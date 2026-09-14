#include "world/BiomeGenSwamp.h"

#include "world/BiomeDecorator.h"
#include "world/IBlockAccess.h"
#include "world/WorldChunkManager.h"
#include "world/WorldGenSwamp.h"
#include "util/ColorizerFoliage.h"
#include "util/ColorizerGrass.h"
#include "util/Random.h"

namespace RevisionEngine
{

BiomeGenSwamp::BiomeGenSwamp(int i) : BiomeGenBase(i)
{
    biomeDecorator->treesPerChunk = 2;
    biomeDecorator->flowersPerChunk = -999;
    biomeDecorator->deadBushPerChunk = 1;
    biomeDecorator->mushroomsPerChunk = 8;
    biomeDecorator->reedsPerChunk = 10;
    biomeDecorator->clayPerChunk = 1;
    biomeDecorator->waterlilyPerChunk = 4;
    waterColorMultiplier = 0xe0ffae;
}

WorldGenerator* BiomeGenSwamp::getRandomWorldGenForTrees(RevisionEngine::util::Random& random)
{
    (void)random;
    return worldGenSwamp;
}

int BiomeGenSwamp::getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    double d = iblockaccess->getWorldChunkManager()->getTemperature(i, j, k);
    double d1 = iblockaccess->getWorldChunkManager()->getRainfall(i, k);
    return ((RevisionEngine::util::ColorizerGrass::getGrassColor(d, d1) & 0xfefefe) + 0x4e0e4e) / 2;
}

int BiomeGenSwamp::getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    double d = iblockaccess->getWorldChunkManager()->getTemperature(i, j, k);
    double d1 = iblockaccess->getWorldChunkManager()->getRainfall(i, k);
    return ((RevisionEngine::util::ColorizerFoliage::getFoliageColor(d, d1) & 0xfefefe) + 0x4e0e4e) / 2;
}

} // namespace RevisionEngine
