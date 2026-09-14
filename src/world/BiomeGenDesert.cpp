#include "world/BiomeGenDesert.h"

#include "world/BiomeDecorator.h"
#include "block/Block.h"

namespace RevisionEngine
{

BiomeGenDesert::BiomeGenDesert(int i) : BiomeGenBase(i)
{
    spawnableCreatureList.clear();
    topBlock = static_cast<std::int8_t>(Block::sand->blockID);
    fillerBlock = static_cast<std::int8_t>(Block::sand->blockID);
    biomeDecorator->treesPerChunk = -999;
    biomeDecorator->deadBushPerChunk = 2;
    biomeDecorator->reedsPerChunk = 50;
    biomeDecorator->cactiPerChunk = 10;
}

} // namespace RevisionEngine
