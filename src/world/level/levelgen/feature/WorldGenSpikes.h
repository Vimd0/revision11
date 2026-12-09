#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Builds the obsidian spikes of the End.
class WorldGenSpikes : public WorldGenerator
{
public:
    explicit WorldGenSpikes(int i);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;
    bool generateWithIndex(World* world, RevisionEngine::util::Random& random, int i, int j, int k, int index, int radius);
    bool generateWithIndexYaw(World* world, float yaw, int i, int j, int k, int index, int radius);

private:
    int field_40197_a;
};

} // namespace RevisionEngine

