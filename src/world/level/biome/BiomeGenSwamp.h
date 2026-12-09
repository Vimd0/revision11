#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class WorldGenerator;

class BiomeGenSwamp : public BiomeGenBase
{
    friend class BiomeGenBase;
public:
    int getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k) override;
    WorldGenerator* getRandomWorldGenForTrees(RevisionEngine::util::Random& random) override;

protected:
    BiomeGenSwamp(int i);
};

} // namespace RevisionEngine
