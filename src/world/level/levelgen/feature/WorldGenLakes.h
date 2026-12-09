#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places a lake of water or lava.
class WorldGenLakes : public WorldGenerator
{
public:
    explicit WorldGenLakes(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int blockIndex;
};

} // namespace RevisionEngine

