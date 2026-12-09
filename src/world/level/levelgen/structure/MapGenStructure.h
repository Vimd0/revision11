#pragma once

#include "world/level/levelgen/MapGenBase.h"

#include <cstdint>
#include <unordered_map>
#include <vector>

namespace RevisionEngine
{

class ChunkPosition;
class StructureStart;

// Finds and places structure starts in chunks.
class MapGenStructure : public MapGenBase
{
public:
    MapGenStructure();
    ~MapGenStructure() override;

    void generate(IChunkProvider* ichunkprovider, World* world, int i, int j, std::uint8_t* abyte0) override;
    bool generateStructuresInChunk(World* world, RevisionEngine::util::Random& random, int i, int j);
    bool func_40483_a(int i, int j, int k);
    ChunkPosition* func_40484_a(World* world, int i, int j, int k);

protected:
    std::unordered_map<std::int64_t, StructureStart*> coordMap;

    void recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0) override;
    virtual std::vector<ChunkPosition*>* func_40482_a();
    virtual bool canSpawnStructureAtCoords(int i, int j) = 0;
    virtual StructureStart* getStructureStart(int i, int j) = 0;
};

} // namespace RevisionEngine

