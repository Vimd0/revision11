#include "world/level/levelgen/structure/MapGenMineshaft.h"

#include <algorithm>
#include <cstdlib>

#include "world/level/levelgen/structure/StructureMineshaftStart.h"
#include "util/Random.h"

namespace RevisionEngine
{

MapGenMineshaft::MapGenMineshaft() : MapGenStructure()
{
}

bool MapGenMineshaft::canSpawnStructureAtCoords(int i, int j)
{
    return rand.nextInt(100) == 0 && rand.nextInt(80) < std::max(std::abs(i), std::abs(j));
}

StructureStart* MapGenMineshaft::getStructureStart(int i, int j)
{
    return new StructureMineshaftStart(worldObj, rand, i, j);
}

} // namespace RevisionEngine
