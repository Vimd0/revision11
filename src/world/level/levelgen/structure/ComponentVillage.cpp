#include "world/level/levelgen/structure/ComponentVillage.h"

#include <algorithm>

#include "world/level/levelgen/structure/ComponentVillageStartPiece.h"
#include "world/entity/EntityVillager.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureVillagePieces.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentVillage::ComponentVillage(int i) : StructureComponent(i) , villagersSpawned(0)
{
}

StructureComponent* ComponentVillage::func_35077_a(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j)
{
    switch (coordBaseMode)
    {
        case 2:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX - 1, boundingBox.minY + i, boundingBox.minZ + j, 1, getComponentType());

        case 0:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX - 1, boundingBox.minY + i, boundingBox.minZ + j, 1, getComponentType());

        case 1:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.minZ - 1, 2, getComponentType());

        case 3:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.minZ - 1, 2, getComponentType());
    }
    return nullptr;
}

StructureComponent* ComponentVillage::func_35076_b(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j)
{
    switch (coordBaseMode)
    {
        case 2:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.maxX + 1, boundingBox.minY + i, boundingBox.minZ + j, 3, getComponentType());

        case 0:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.maxX + 1, boundingBox.minY + i, boundingBox.minZ + j, 3, getComponentType());

        case 1:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.maxZ + 1, 0, getComponentType());

        case 3:
            return StructureVillagePieces::getNextStructureComponent(componentvillagestartpiece, list, random, boundingBox.minX + j, boundingBox.minY + i, boundingBox.maxZ + 1, 0, getComponentType());
    }
    return nullptr;
}

int ComponentVillage::getAverageGroundLevel(World* world, StructureBoundingBox structureboundingbox)
{
    int i = 0;
    int j = 0;
    for (int k = boundingBox.minZ; k <= boundingBox.maxZ; k++)
    {
        for (int l = boundingBox.minX; l <= boundingBox.maxX; l++)
        {
            if (structureboundingbox.isVecInside(l, 64, k))
            {
                i += std::max(world->getTopSolidOrLiquidBlock(l, k), world->worldProvider->func_46066_g());
                j++;
            }
        }
    }

    if (j == 0)
    {
        return -1;
    }
    else
    {
        return i / j;
    }
}

bool ComponentVillage::canVillageGoDeeper(StructureBoundingBox structureboundingbox)
{
    // Java passes the box as a (possibly null) reference and checks
    // `structureboundingbox != null && structureboundingbox.minY > 10`;
    // here it is always a value, so only the depth check remains.
    return structureboundingbox.minY > 10;
}

void ComponentVillage::spawnVillagers(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l)
{
    if (villagersSpawned >= l)
    {
        return;
    }
    int i1 = villagersSpawned;
    do
    {
        if (i1 >= l)
        {
            break;
        }
        int j1 = getXWithOffset(i + i1, k);
        int k1 = getYWithOffset(j);
        int l1 = getZWithOffset(i + i1, k);
        if (!structureboundingbox.isVecInside(j1, k1, l1))
        {
            break;
        }
        villagersSpawned++;
        // getVillagerType(i1)), then setLocationAndAngles and spawn. The villager takes the profession via setProfession().
        EntityVillager* entityvillager = new EntityVillager(world);
        entityvillager->setProfession(getVillagerType(i1));
        entityvillager->setLocationAndAngles(j1 + 0.5, k1, l1 + 0.5, 0.0f, 0.0f);
        world->spawnEntityInWorld(entityvillager);
        i1++;
    }
    while (true);
}

int ComponentVillage::getVillagerType(int i)
{
    (void)i;
    return 0;
}

} // namespace RevisionEngine

