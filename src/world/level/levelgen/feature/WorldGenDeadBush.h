#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

class WorldGenDeadBush : public WorldGenerator
{
public:
    explicit WorldGenDeadBush(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int deadBushID;
};

} // namespace RevisionEngine

