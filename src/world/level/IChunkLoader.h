#pragma once

namespace RevisionEngine
{

class Chunk;
class World;

class IChunkLoader
{
public:
    virtual ~IChunkLoader() = default;

    virtual Chunk* loadChunk(World* world, int i, int j) = 0;
    virtual void saveChunk(World* world, Chunk* chunk) = 0;
    virtual void saveExtraChunkData(World* world, Chunk* chunk) = 0;
    virtual void func_814_a() = 0;
    virtual void saveExtraData() = 0;
};

} // namespace RevisionEngine
