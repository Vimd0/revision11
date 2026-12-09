#pragma once

#include "world/level/WorldChunkManager.h"

namespace RevisionEngine
{

class BiomeGenBase;

// Chunk manager with one biome and fixed heat for the Nether.
class WorldChunkManagerHell : public WorldChunkManager
{
public:
    WorldChunkManagerHell(BiomeGenBase* biomegenbase, float f, float f1);

    BiomeGenBase* getBiomeGenAtChunkCoord(ChunkCoordIntPair* chunkcoordintpair) override;
    BiomeGenBase* getBiomeGenAt(int i, int j) override;
    BiomeGenBase** loadRendererData(int i, int j, int k, int l) override;
    BiomeGenBase** func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l) override;
    float* getTemperatures(float* af, int i, int j, int k, int l) override;
    float* initTemperatureCache(int i, int j, int k, int l) override;
    float* getRainfall(float* af, int i, int j, int k, int l) override;
    float getRainfall(int i, int j) override;
    BiomeGenBase** loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l) override;
    BiomeGenBase** getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag) override;
    ChunkPosition* func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random) override;
    bool areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list) override;

private:
    BiomeGenBase* biomeGenerator;
    float hellTemperature;
    float field_4199_g;
};

} // namespace RevisionEngine
