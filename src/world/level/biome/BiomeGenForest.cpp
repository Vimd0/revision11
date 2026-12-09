#include "world/level/biome/BiomeGenForest.h"

#include "world/level/biome/BiomeDecorator.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/levelgen/feature/WorldGenBigTree.h"
#include "world/level/levelgen/feature/WorldGenForest.h"
#include "world/level/levelgen/feature/WorldGenTrees.h"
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
