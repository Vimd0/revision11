#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Grows a wide spruce tree.
class WorldGenTaiga2 : public WorldGenerator
{
public:
    explicit WorldGenTaiga2(bool flag);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
};

} // namespace RevisionEngine

