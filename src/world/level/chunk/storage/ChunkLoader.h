#pragma once

#include "world/level/IChunkLoader.h"

#include <filesystem>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Chunk;
class World;

// Loads and saves chunk data as NBT files in a world folder.
class ChunkLoader : public IChunkLoader
{
public:
    ChunkLoader(const std::filesystem::path& file, bool flag);

    Chunk* loadChunk(World* world, int i, int j) override;
    void saveChunk(World* world, Chunk* chunk) override;
    void saveExtraChunkData(World* world, Chunk* chunk) override;
    void func_814_a() override;
    void saveExtraData() override;

    static void storeChunkInCompound(Chunk* chunk, World* world, nbt::NBTTagCompound* nbt);

    static Chunk* loadChunkIntoWorldFromCompound(World* world, nbt::NBTTagCompound* nbt);

private:
    std::filesystem::path savesDirectory;
    bool mode;
};

} // namespace RevisionEngine

