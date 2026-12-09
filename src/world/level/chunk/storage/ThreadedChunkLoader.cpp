#include "world/level/chunk/storage/ThreadedChunkLoader.h"

#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/storage/ChunkLoader.h"
#include "world/level/chunk/storage/RegionFile.h"
#include "world/level/chunk/storage/RegionFileCache.h"
#include "world/level/chunk/storage/ThreadedFileIOBase.h"
#include "world/level/World.h"
#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "platform/AppPlatform.h"

#include <cstdio>

namespace RevisionEngine
{

ThreadedChunkLoader::ThreadedChunkLoader(const std::filesystem::path& file)
    : pendingChunkList(),
      pendingChunkCoords(),
      chunkSaveLock(),
      chunkSaveLocation(file)
      {
}

Chunk* ThreadedChunkLoader::loadChunk(World* world, int i, int j)
{
    nbt::NBTTagCompound* nbttagcompound = nullptr;
    bool ownedNbt = false;
    ChunkCoordIntPair chunkcoordintpair(i, j);

    // Check pending writes first (may have a more recent version).
    // NOTE: When the NBT comes from a pending entry we do NOT own it;
    // the IO thread will write and free it later. We must not delete
    // it here, otherwise writeNextIO hits use-after-free / heap corruption.
    {
        std::lock_guard<std::mutex> lock(chunkSaveLock);
        std::int64_t key = ChunkCoordIntPair::chunkXZ2Int(i, j);
        if (pendingChunkCoords.find(key) != pendingChunkCoords.end())
        {
            for (auto* pending : pendingChunkList)
            {
                if (pending->field_40739_a->equals(chunkcoordintpair))
                {
                    nbttagcompound = pending->field_40738_b;
                    ownedNbt = false;
                    break;
                }
            }
        }
    }

    if (nbttagcompound == nullptr)
    {
        // Read from the region file — we own this NBT.
        std::istream* in = RegionFileCache::getChunkInputStream(chunkSaveLocation, i, j);
        if (in != nullptr)
        {
            nbttagcompound = nbt::CompressedStreamTools::read(*in);
            delete in;
        }
        if (nbttagcompound == nullptr)
        {
            RevisionEngine::platform::logMessage("[chunk] %d,%d could not be decoded; regenerating it\n", i, j);
            return nullptr;
        }
        ownedNbt = true;
    }

    if (!nbttagcompound->hasKey("Level"))
    {
        RevisionEngine::platform::logMessage("[chunk] %d,%d is missing level data; regenerating it\n", i, j);
        if (ownedNbt) delete nbttagcompound;
        return nullptr;
    }
    if (!nbttagcompound->getCompoundTag("Level")->hasKey("Blocks"))
    {
        RevisionEngine::platform::logMessage("[chunk] %d,%d is missing block data; regenerating it\n", i, j);
        if (ownedNbt) delete nbttagcompound;
        return nullptr;
    }

    Chunk* chunk = ChunkLoader::loadChunkIntoWorldFromCompound(
        world, nbttagcompound->getCompoundTag("Level"));

    if (chunk == nullptr)
    {
        if (ownedNbt) delete nbttagcompound;
        return nullptr;
    }

    if (!chunk->isAtLocation(i, j))
    {
        std::printf("Chunk file at %d,%d is in the wrong location; relocating. " "(Expected %d, %d, got %d, %d)\n", i, j, i, j, chunk->xPosition, chunk->zPosition);
        nbttagcompound->getCompoundTag("Level")->setInteger("xPos", i);
        nbttagcompound->getCompoundTag("Level")->setInteger("zPos", j);
        delete chunk;
        chunk = ChunkLoader::loadChunkIntoWorldFromCompound(world, nbttagcompound->getCompoundTag("Level"));
    }

    if (chunk != nullptr)
    {
        chunk->removeUnknownBlocks();
    }

    if (ownedNbt) delete nbttagcompound;
    return chunk;
}

void ThreadedChunkLoader::saveChunk(World* world, Chunk* chunk)
{
    world->checkSessionLock();
    try
    {
        nbt::NBTTagCompound* nbt = new nbt::NBTTagCompound();
        nbt::NBTTagCompound* level = new nbt::NBTTagCompound();
        nbt->setTag("Level", level);
        ChunkLoader::storeChunkInCompound(chunk, world, level);
        // Heap-allocate the coords — queueChunkMap takes ownership via the
        // pending entry, which is freed on the IO thread after writing.
        ChunkCoordIntPair* coords = new ChunkCoordIntPair(chunk->getChunkCoordIntPair());
        queueChunkMap(coords, nbt);
    }
    catch (...)
    {
        std::fprintf(stderr, "ThreadedChunkLoader: exception saving chunk\n");
    }
}

void ThreadedChunkLoader::saveExtraChunkData(World*, Chunk*)
{
}

void ThreadedChunkLoader::func_814_a()
{
}

void ThreadedChunkLoader::saveExtraData()
{
}

bool ThreadedChunkLoader::writeNextIO()
{
    ThreadedChunkLoaderPending* pending = nullptr;
    {
        std::lock_guard<std::mutex> lock(chunkSaveLock);
        if (!pendingChunkList.empty())
        {
            pending = pendingChunkList[0];
            pendingChunkList.erase(pendingChunkList.begin());
            pendingChunkCoords.erase(ChunkCoordIntPair::chunkXZ2Int(pending->field_40739_a->chunkXPos, pending->field_40739_a->chunkZPos));
        }
        else
        {
            return false;
        }
    }

    if (pending != nullptr)
    {
        try
        {
            writeChunk(pending);
        }
        catch (...)
        {
            RevisionEngine::platform::logMessage("[chunk] exception writing chunk\n");
        }
        delete pending->field_40739_a;
        delete pending->field_40738_b;
        delete pending;
    }
    return true;
}

void ThreadedChunkLoader::queueChunkMap(const ChunkCoordIntPair* coords, nbt::NBTTagCompound* nbt)
{
    std::lock_guard<std::mutex> lock(chunkSaveLock);
    std::int64_t key = ChunkCoordIntPair::chunkXZ2Int(coords->chunkXPos, coords->chunkZPos);
    if (pendingChunkCoords.find(key) != pendingChunkCoords.end())
    {
        // Replace existing entry for the same chunk.
        for (auto& pending : pendingChunkList)
        {
            if (pending->field_40739_a->equals(*coords))
            {
                delete pending->field_40739_a;
                delete pending->field_40738_b;
                pending->field_40739_a = coords;
                pending->field_40738_b = nbt;
                return;
            }
        }
    }
    // New entry — add to the queue.
    pendingChunkList.push_back(new ThreadedChunkLoaderPending(coords, nbt));
    pendingChunkCoords.insert(key);
    ThreadedFileIOBase::threadedIOInstance().queueIO(this);
}

void ThreadedChunkLoader::writeChunk(const ThreadedChunkLoaderPending* pending)
{
    ChunkDataOutputStream* out = RegionFileCache::getChunkOutputStream(chunkSaveLocation, pending->field_40739_a->chunkXPos, pending->field_40739_a->chunkZPos);
    if (out != nullptr)
    {
        nbt::CompressedStreamTools::writeTo(*pending->field_40738_b, *out);
        out->flush();
        delete out;
    }
}

} // namespace RevisionEngine

