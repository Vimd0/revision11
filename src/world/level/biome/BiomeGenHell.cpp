#include "world/level/biome/BiomeGenHell.h"

#include "world/entity/SpawnListEntry.h"

namespace RevisionEngine
{

BiomeGenHell::BiomeGenHell(int i) : BiomeGenBase(i)
{
    spawnableMonsterList.clear();
    spawnableCreatureList.clear();
    spawnableWaterCreatureList.clear();
    spawnableMonsterList.push_back(new SpawnListEntry("Ghast", 50, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("PigZombie", 100, 4, 4));
    spawnableMonsterList.push_back(new SpawnListEntry("LavaSlime", 1, 4, 4));
}

} // namespace RevisionEngine
