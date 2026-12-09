#include "world/level/biome/BiomeGenBeach.h"

#include "world/level/biome/BiomeDecorator.h"
#include "world/level/block/Block.h"

namespace RevisionEngine
{

BiomeGenBeach::BiomeGenBeach(int i) : BiomeGenBase(i)
{
    spawnableCreatureList.clear();
    topBlock = static_cast<std::int8_t>(Block::sand->blockID);
    fillerBlock = static_cast<std::int8_t>(Block::sand->blockID);
    biomeDecorator->treesPerChunk = -999;
    biomeDecorator->deadBushPerChunk = 0;
    biomeDecorator->reedsPerChunk = 0;
    biomeDecorator->cactiPerChunk = 0;
}

} // namespace RevisionEngine
