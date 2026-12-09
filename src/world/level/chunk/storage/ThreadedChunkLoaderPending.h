#pragma once

#include "nbt/NBTTagCompound.h"
#include "world/level/chunk/ChunkCoordIntPair.h"

namespace RevisionEngine
{

// One queued chunk load: chunk coordinates and its NBT tag.
class ThreadedChunkLoaderPending
{
public:
    const ChunkCoordIntPair* field_40739_a;
    RevisionEngine::nbt::NBTTagCompound* field_40738_b;

    ThreadedChunkLoaderPending(const ChunkCoordIntPair* chunkcoordintpair, RevisionEngine::nbt::NBTTagCompound* nbttagcompound) : field_40739_a(chunkcoordintpair), field_40738_b(nbttagcompound)
    {
    }
};

} // namespace RevisionEngine
