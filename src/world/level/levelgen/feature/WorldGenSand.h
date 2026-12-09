#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Places sand patches on beaches and shores.
class WorldGenSand : public WorldGenerator
{
public:
    WorldGenSand(int i, int j);

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int sandID;
    int field_35263_b;
};

} // namespace RevisionEngine

