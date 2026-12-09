#include "world/level/levelgen/structure/MapGenVillage.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/levelgen/structure/StructureStart.h"
#include "world/level/levelgen/structure/StructureVillageStart.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/Random.h"

namespace RevisionEngine
{

std::vector<BiomeGenBase*>& MapGenVillage::villageSpawnBiomes()
{
    static std::vector<BiomeGenBase*> list = { BiomeGenBase::plains, BiomeGenBase::desert };
    return list;
}

MapGenVillage::MapGenVillage(int i, int worldSizeBlocks) : MapGenStructure(), field_46060_f(i), worldSizeBlocks(worldSizeBlocks)
{
}

bool MapGenVillage::canSpawnStructureAtCoords(int i, int j)
{
    // Console tightens village spacing inside its small finite maps; superflat keeps 32.
    const bool superflat = field_46060_f != 0;
    int byte0 = (worldSizeBlocks > 0 && !superflat) ? 16 : 32;
    int byte1 = 8;
    int k = i;
    int l = j;
    if (i < 0)
    {
        i -= byte0 - 1;
    }
    if (j < 0)
    {
        j -= byte0 - 1;
    }
    int i1 = i / byte0;
    int j1 = j / byte0;
    RevisionEngine::util::Random* random = worldObj->setRandomSeed(i1, j1, 0x9e7f70);
    i1 *= byte0;
    j1 *= byte0;
    i1 += random->nextInt(byte0 - byte1);
    j1 += random->nextInt(byte0 - byte1);
    i = k;
    j = l;
    if (i == i1 && j == j1)
    {
        bool flag = worldObj->getWorldChunkManager()->areBiomesViable(i * 16 + 8, j * 16 + 8, 0, villageSpawnBiomes());
        if (flag)
        {
            return true;
        }
    }
    return false;
}

StructureStart* MapGenVillage::getStructureStart(int i, int j)
{
    return new StructureVillageStart(worldObj, rand, i, j, field_46060_f, worldSizeBlocks);
}

} // namespace RevisionEngine
