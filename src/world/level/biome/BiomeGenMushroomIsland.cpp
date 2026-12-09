#include "world/level/biome/BiomeGenMushroomIsland.h"

#include "world/level/biome/BiomeDecorator.h"
#include "world/level/block/BlockMycelium.h"
#include "world/entity/SpawnListEntry.h"

namespace RevisionEngine
{

BiomeGenMushroomIsland::BiomeGenMushroomIsland(int i) : BiomeGenBase(i)
{
    biomeDecorator->treesPerChunk = -100;
    biomeDecorator->flowersPerChunk = -100;
    biomeDecorator->grassPerChunk = -100;
    biomeDecorator->mushroomsPerChunk = 1;
    biomeDecorator->bigMushroomsPerChunk = 1;
    topBlock = static_cast<std::int8_t>(Block::mycelium->blockID);
    spawnableMonsterList.clear();
    spawnableCreatureList.clear();
    spawnableWaterCreatureList.clear();
    spawnableCreatureList.push_back(new SpawnListEntry("MushroomCow", 8, 4, 8));
}

} // namespace RevisionEngine
