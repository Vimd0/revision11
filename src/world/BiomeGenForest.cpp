#include "world/BiomeGenForest.h"

#include "world/BiomeDecorator.h"
#include "world/SpawnListEntry.h"
#include "world/WorldGenBigTree.h"
#include "world/WorldGenForest.h"
#include "world/WorldGenTrees.h"
#include "util/Random.h"

namespace RevisionEngine
{

BiomeGenForest::BiomeGenForest(int i) : BiomeGenBase(i)
{
    spawnableCreatureList.push_back(new SpawnListEntry("Wolf", 5, 4, 4));
    biomeDecorator->treesPerChunk = 10;
    biomeDecorator->grassPerChunk = 2;
}

WorldGenerator* BiomeGenForest::getRandomWorldGenForTrees(RevisionEngine::util::Random& random)
{
    if (random.nextInt(5) == 0)
    {
        return worldGenForest;
    }
    if (random.nextInt(10) == 0)
    {
        return worldGenBigTree;
    }
    else
    {
        return worldGenTrees;
    }
}

} // namespace RevisionEngine
