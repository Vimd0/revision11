#include "world/level/chunk/ChunkProviderFlat.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/levelgen/structure/MapGenVillage.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/WorldInfo.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

ChunkProviderFlat::ChunkProviderFlat(World* world, std::int64_t l, bool flag) : field_46055_a(world), field_46053_b(new RevisionEngine::util::Random(l)), field_46054_c(flag), field_46052_d(new MapGenVillage(1, world->getWorldSizeBlocks()))
{
}

ChunkProviderFlat::~ChunkProviderFlat()
{
    delete field_46052_d;
}

void ChunkProviderFlat::func_46051_a(std::uint8_t* abyte0)
{
    int i = field_46055_a->worldHeight;
    for (int j = 0; j < 16; j++)
    {
        for (int k = 0; k < 16; k++)
        {
            for (int l = 0; l < i; l++)
            {
                int i1 = 0;
                if (l == 0)
                {
                    i1 = Block::bedrock->blockID;
                }
                else if (l <= 2)
                {
                    i1 = Block::dirt->blockID;
                }
                else if (l == 3)
                {
                    i1 = Block::grass->blockID;
                }
                abyte0[j << 11 | k << 7 | l] = (std::uint8_t)i1;
            }
        }
    }
}

Chunk* ChunkProviderFlat::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

Chunk* ChunkProviderFlat::provideChunk(int i, int j)
{
    if (field_46055_a->isFiniteWorld() && !field_46055_a->isWithinWorldChunkBounds(i, j))
    {
        if (field_46055_a->getWorldInfo()->getWorldSize() == EnumWorldSize::POCKET)
        {
            // Pocket flat worlds stop dead at the border.
            return new EmptyChunk(field_46055_a, i, j);
        }
        // Console flat maps continue the same grass plain outside the map, so the horizon still looks endless.
        std::uint8_t* outsideBlocks = new std::uint8_t[16 * field_46055_a->worldHeight * 16]();
        Chunk* outsideChunk = new Chunk(field_46055_a, outsideBlocks, i, j);
        func_46051_a(outsideBlocks);
        outsideChunk->generateSkylightMap();
        // Visual-only continuation past the border, never persisted.
        outsideChunk->neverSave = true;
        return outsideChunk;
    }
    std::uint8_t* abyte0 = new std::uint8_t[16 * field_46055_a->worldHeight * 16]();
    Chunk* chunk = new Chunk(field_46055_a, abyte0, i, j);
    func_46051_a(abyte0);
    if (field_46054_c)
    {
        field_46052_d->generate(this, field_46055_a, i, j, abyte0);
    }
    chunk->generateSkylightMap();
    return chunk;
}

bool ChunkProviderFlat::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

void ChunkProviderFlat::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    if (field_46055_a->isFiniteWorld() && !field_46055_a->isWithinWorldChunkBounds(i, j))
    {
        return;
    }
    field_46053_b->setSeed(field_46055_a->getWorldSeed());
    std::int64_t l = (field_46053_b->nextLong() / 2L) * 2L + 1L;
    std::int64_t l1 = (field_46053_b->nextLong() / 2L) * 2L + 1L;
    field_46053_b->setSeed((std::int64_t)i * l + (std::int64_t)j * l1 ^ field_46055_a->getWorldSeed());
    if (field_46054_c)
    {
        field_46052_d->generateStructuresInChunk(field_46055_a, *field_46053_b, i, j);
    }
}

bool ChunkProviderFlat::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderFlat::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderFlat::canSave()
{
    return true;
}

std::string ChunkProviderFlat::makeString()
{
    return "FlatLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderFlat::func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    (void)j;
    (void)k;
    WorldChunkManager* worldchunkmanager = field_46055_a->getWorldChunkManager();
    if (worldchunkmanager == nullptr)
    {
        return nullptr;
    }
    BiomeGenBase* biomegenbase = worldchunkmanager->getBiomeGenAtChunkCoord(new ChunkCoordIntPair(i >> 4, k >> 4));
    if (biomegenbase == nullptr)
    {
        return nullptr;
    }
    return &biomegenbase->getSpawnableList(enumcreaturetype);
}

ChunkPosition* ChunkProviderFlat::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    (void)world;
    (void)s;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

} // namespace RevisionEngine
