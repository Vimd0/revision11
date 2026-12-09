#pragma once

#include <string>

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ItemStack;

// Builds a mossy cobblestone dungeon with a spawner and chests.
class WorldGenDungeons : public WorldGenerator
{
public:
    WorldGenDungeons();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    ItemStack* pickCheckLootItem(RevisionEngine::util::Random& random);
    std::string pickMobSpawner(RevisionEngine::util::Random& random);
};

} // namespace RevisionEngine

