#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Grows a tall spruce tree.
class WorldGenTaiga1 : public WorldGenerator
{
public:
    WorldGenTaiga1();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

