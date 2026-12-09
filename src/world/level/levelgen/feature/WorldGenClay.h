#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenClay : public WorldGenerator
{
public:
    explicit WorldGenClay(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int clayBlockId;
    int numberOfBlocks;
};

} // namespace RevisionEngine

