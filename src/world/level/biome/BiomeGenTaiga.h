#pragma once

#include "world/level/biome/BiomeGenBase.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class WorldGenerator;

// Taiga biome with spruce trees and snow.
class BiomeGenTaiga : public BiomeGenBase
{
public:
    BiomeGenTaiga(int i);

    WorldGenerator* getRandomWorldGenForTrees(RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
