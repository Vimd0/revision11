#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// places a liquid block where a 3-solid/1-air pocket was carved by caves.
class WorldGenLiquids : public WorldGenerator
{
public:
    explicit WorldGenLiquids(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int liquidBlockId;
};

} // namespace RevisionEngine

