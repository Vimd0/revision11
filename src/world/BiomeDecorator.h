#pragma once

#include "world/WorldGenerator.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;
class BiomeGenBase;

// sand/clay patches, trees, plants, mushrooms, reeds, pumpkins, cacti and
// water/lava springs for one chunk; per-biome counts are set by the biome
// subclasses. The generateLakes flag only controls the WorldGenLiquids springs.
class BiomeDecorator
{
public:
    BiomeDecorator(BiomeGenBase* biomegenbase);
    virtual ~BiomeDecorator() = default;

    int waterlilyPerChunk;
    int treesPerChunk;
    int flowersPerChunk;
    int grassPerChunk;
    int deadBushPerChunk;
    int mushroomsPerChunk;
    int reedsPerChunk;
    int cactiPerChunk;
    int sandPerChunk;
    int sandPerChunk2;
    int clayPerChunk;
    int bigMushroomsPerChunk;
    bool generateLakes;

    void decorate(World* world, RevisionEngine::util::Random& random, int i, int j);

protected:
    World* currentWorld;
    RevisionEngine::util::Random* randomGenerator;
    int chunk_X;
    int chunk_Z;
    BiomeGenBase* biome;
    WorldGenerator* clayGen;
    WorldGenerator* sandGen;
    WorldGenerator* gravelAsSandGen;
    WorldGenerator* dirtGen;
    WorldGenerator* gravelGen;
    WorldGenerator* coalGen;
    WorldGenerator* ironGen;
    WorldGenerator* goldGen;
    WorldGenerator* redstoneGen;
    WorldGenerator* diamondGen;
    WorldGenerator* lapisGen;
    WorldGenerator* plantYellowGen;
    WorldGenerator* plantRedGen;
    WorldGenerator* mushroomBrownGen;
    WorldGenerator* mushroomRedGen;
    WorldGenerator* bigMushroomGen;
    WorldGenerator* reedGen;
    WorldGenerator* cactusGen;
    WorldGenerator* waterlilyGen;

    virtual void decorate();
    void genStandardOre1(int i, WorldGenerator* worldgenerator, int j, int k);
    void genStandardOre2(int i, WorldGenerator* worldgenerator, int j, int k);
    void generateOres();

private:
    struct DeferredDecoration
    {
        World* world;
        RevisionEngine::util::Random* random;
        int x;
        int z;
    };

    std::vector<DeferredDecoration> deferredDecorations;
};

} // namespace RevisionEngine

