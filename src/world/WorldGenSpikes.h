#pragma once

#include "world/WorldGenerator.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

class WorldGenSpikes : public WorldGenerator
{
public:
    explicit WorldGenSpikes(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int field_40197_a;
};

} // namespace RevisionEngine

