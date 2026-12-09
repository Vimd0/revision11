#include "world/level/levelgen/structure/MapGenNetherBridge.h"

#include "world/entity/SpawnListEntry.h"
#include "world/level/levelgen/structure/StructureNetherBridgeStart.h"
#include "world/level/levelgen/structure/StructureStart.h"
#include "world/level/World.h"

namespace RevisionEngine
{

MapGenNetherBridge::MapGenNetherBridge()
{
    field_40486_a.push_back(new SpawnListEntry("Blaze", 10, 2, 3));
    field_40486_a.push_back(new SpawnListEntry("PigZombie", 10, 4, 4));
    field_40486_a.push_back(new SpawnListEntry("LavaSlime", 3, 4, 4));
}

std::vector<SpawnListEntry*>& MapGenNetherBridge::func_40485_b()
{
    return field_40486_a;
}

bool MapGenNetherBridge::canSpawnStructureAtCoords(int i, int j)
{
    if (worldObj != nullptr && worldObj->isFiniteWorld())
    {
        // Console forces a single fortress into a 7x7 chunk area of the small Nether.
        if (!fortressSpotSelected)
        {
            rand.setSeed(worldObj->getWorldSeed());
            rand.nextInt();
            const int chunk = rand.nextInt(49);
            fortressChunkX = chunk % 7;
            fortressChunkZ = chunk / 7;
            fortressSpotSelected = true;
        }
        return i == fortressChunkX && j == fortressChunkZ;
    }
    int k = i >> 4;
    int l = j >> 4;
    rand.setSeed(static_cast<int64_t>(k ^ static_cast<int64_t>(l) << 4) ^ worldObj->getWorldSeed());
    rand.nextInt();
    if (rand.nextInt(3) != 0)
    {
        return false;
    }
    if (i != (k << 4) + 4 + rand.nextInt(8))
    {
        return false;
    }
    return j == (l << 4) + 4 + rand.nextInt(8);
}

StructureStart* MapGenNetherBridge::getStructureStart(int i, int j)
{
    return new StructureNetherBridgeStart(worldObj, rand, i, j);
}

} // namespace RevisionEngine
