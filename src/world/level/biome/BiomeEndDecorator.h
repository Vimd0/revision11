#pragma once

#include "world/level/biome/BiomeDecorator.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;
class BiomeGenBase;
class PocketRandom;
class WorldGenSpikes;

// End decorator that places the obsidian pillars and exit portal.
class BiomeEndDecorator : public BiomeDecorator
{
public:
    explicit BiomeEndDecorator(BiomeGenBase* biomegenbase);

    void decoratePocket(World* world, PocketRandom& random, int i, int j);

protected:
    void decorate() override;

    WorldGenSpikes* spikeGen;
    int endHighestY;
    PocketRandom* pocketRandom;
    void placeEndPodium();
};

} // namespace RevisionEngine

