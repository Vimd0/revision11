#include "world/BiomeGenTaiga.h"

#include "world/BiomeDecorator.h"
#include "world/SpawnListEntry.h"
#include "world/WorldGenTaiga1.h"
#include "world/WorldGenTaiga2.h"
#include "util/Random.h"

namespace RevisionEngine
{

BiomeGenTaiga::BiomeGenTaiga(int i) : BiomeGenBase(i)
{
    spawnableCreatureList.push_back(new SpawnListEntry("Wolf", 8, 4, 4));
    biomeDecorator->treesPerChunk = 10;
    biomeDecorator->grassPerChunk = 1;
}

WorldGenerator* BiomeGenTaiga::getRandomWorldGenForTrees(RevisionEngine::util::Random& random)
{
    if (random.nextInt(3) == 0)
    {
        return new WorldGenTaiga1();
    }
    else
    {
        return new WorldGenTaiga2(false);
    }
}

} // namespace RevisionEngine
