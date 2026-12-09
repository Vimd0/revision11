#pragma once

#include "world/level/IChunkLoader.h"
#include "world/level/chunk/storage/IThreadedFileIO.h"
#include "world/level/chunk/storage/ThreadedChunkLoaderPending.h"

#include <cstdint>
#include <filesystem>
#include <mutex>
#include <unordered_set>
#include <vector>

namespace RevisionEngine
{

// Chunk loader that writes chunk data on the background I/O thread.
class ThreadedChunkLoader : public IChunkLoader, public IThreadedFileIO
{
public:
    explicit ThreadedChunkLoader(const std::filesystem::path& file);
    ~ThreadedChunkLoader() override = default;

    ThreadedChunkLoader(const ThreadedChunkLoader&) = delete;
    ThreadedChunkLoader& operator=(const ThreadedChunkLoader&) = delete;

    // IChunkLoader
    Chunk* loadChunk(World* world, int i, int j) override;
    void saveChunk(World* world, Chunk* chunk) override;
    void saveExtraChunkData(World* world, Chunk* chunk) override;
    void func_814_a() override;
    void saveExtraData() override;

    // IThreadedFileIO
    bool writeNextIO() override;

private:
    void queueChunkMap(const ChunkCoordIntPair* coords, RevisionEngine::nbt::NBTTagCompound* nbt);

    void writeChunk(const ThreadedChunkLoaderPending* pending);

    std::vector<ThreadedChunkLoaderPending*> pendingChunkList;
    // Keyed by ChunkCoordIntPair::chunkXZ2Int for O(1) contains-check.
    std::unordered_set<std::int64_t> pendingChunkCoords;
    std::mutex chunkSaveLock;
    std::filesystem::path chunkSaveLocation;
};

} // namespace RevisionEngine

