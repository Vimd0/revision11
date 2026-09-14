#include "world/MapGenNetherBridge.h"

#include "world/SpawnListEntry.h"
#include "world/StructureNetherBridgeStart.h"
#include "world/World.h"

namespace RevisionEngine
{

MapGenNetherBridge::MapGenNetherBridge()
{
    field_40486_a.push_back(new SpawnListEntry("Blaze", 10, 2, 3));
    field_40486_a.push_back(new SpawnListEntry("PigZombie", 10, 4, 4));
    field_40486_a.push_back(new SpawnListEntry("MagmaCube", 3, 4, 4));
}

std::vector<SpawnListEntry*>& MapGenNetherBridge::func_40485_b()
{
    return field_40486_a;
}

bool MapGenNetherBridge::canSpawnStructureAtCoords(int i, int j)
{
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
