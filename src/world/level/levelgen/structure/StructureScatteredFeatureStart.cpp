#include "world/level/levelgen/structure/StructureScatteredFeatureStart.h"

#include "world/level/levelgen/structure/ScatteredFeaturePieces.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureScatteredFeatureStart::StructureScatteredFeatureStart(World* world, RevisionEngine::util::Random& random, int chunkX, int chunkZ) : StructureStart()
{
    (void)world;
    components.push_back(new DesertPyramidPiece(random, chunkX * 16, chunkZ * 16));
    updateBoundingBox();
}

} // namespace RevisionEngine