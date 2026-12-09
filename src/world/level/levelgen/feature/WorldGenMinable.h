#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenMinable : public WorldGenerator
{
public:
    WorldGenMinable(int i, int j);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int minableBlockId;
    int numberOfBlocks;
};

} // namespace RevisionEngine

