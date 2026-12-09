#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// Grows swamp trees with vines.
class WorldGenSwamp : public WorldGenerator
{
public:
    WorldGenSwamp();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    void func_35265_a(World* world, int i, int j, int k, int l);
};

} // namespace RevisionEngine

