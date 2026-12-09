#include "world/level/levelgen/structure/RandomScatteredLargeFeature.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/levelgen/structure/StructureScatteredFeatureStart.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/Random.h"

namespace RevisionEngine
{

RandomScatteredLargeFeature::RandomScatteredLargeFeature() : MapGenStructure()
{
    // Java 1.1 has no jungle biome. Desert hills are the only additional
    // scattered-feature biome available in this world generator.
    allowedBiomes.push_back(BiomeGenBase::desert);
    allowedBiomes.push_back(BiomeGenBase::field_46049_s);
}

bool RandomScatteredLargeFeature::canSpawnStructureAtCoords(int i, int j)
{
    const int featureSpacing = 32;
    const int minFeatureSeparation = 8;

    int x = i;
    int z = j;
    if (x < 0)
    {
        x -= featureSpacing - 1;
    }
    if (z < 0)
    {
        z -= featureSpacing - 1;
    }

    int centerX = x / featureSpacing;
    int centerZ = z / featureSpacing;
    RevisionEngine::util::Random* random = worldObj->setRandomSeed(centerX, centerZ, 14357617);
    centerX *= featureSpacing;
    centerZ *= featureSpacing;
    centerX += random->nextInt(featureSpacing - minFeatureSeparation);
    centerZ += random->nextInt(featureSpacing - minFeatureSeparation);

    if (i == centerX && j == centerZ)
    {
        return worldObj->getWorldChunkManager()->areBiomesViable(i * 16 + 8, j * 16 + 8, 0, allowedBiomes);
    }
    return false;
}

StructureStart* RandomScatteredLargeFeature::getStructureStart(int i, int j)
{
    return new StructureScatteredFeatureStart(worldObj, rand, i, j);
}

} // namespace RevisionEngine