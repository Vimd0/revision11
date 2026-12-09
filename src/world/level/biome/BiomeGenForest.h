#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class WorldGenerator;

// Forest and birch forest biomes.
class BiomeGenForest : public BiomeGenBase
{
public:
    BiomeGenForest(int i);

    WorldGenerator* getRandomWorldGenForTrees(RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
