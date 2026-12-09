#include "world/level/biome/BiomeGenEnd.h"

#include "world/level/biome/BiomeEndDecorator.h"
#include "world/level/block/Block.h"
#include "world/entity/SpawnListEntry.h"

namespace RevisionEngine
{

BiomeGenEnd::BiomeGenEnd(int i) : BiomeGenBase(i)
{
    topBlock = static_cast<std::int8_t>(Block::dirt->blockID);
    fillerBlock = static_cast<std::int8_t>(Block::dirt->blockID);
    spawnableMonsterList.clear();
    spawnableCreatureList.clear();
    spawnableWaterCreatureList.clear();
    spawnableCaveCreatureList.clear();
    spawnableMonsterList.push_back(new SpawnListEntry("Enderman", 10, 4, 4));

    delete biomeDecorator;
    biomeDecorator = new BiomeEndDecorator(this);
}

int BiomeGenEnd::getSkyColorByTemp(float f) const
{
    (void)f;
    return 0;
}

} // namespace RevisionEngine

