#include "world/ChunkLoader.h"

#include "world/Chunk.h"
#include "world/ChunkCoordIntPair.h"
#include "entity/Entity.h"
#include "entity/EntityList.h"
#include "world/NextTickListEntry.h"
#include "world/NibbleArray.h"
#include "world/RegionFile.h"
#include "world/RegionFileCache.h"
#include "tileentity/TileEntity.h"
#include "world/World.h"
#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"

#include <cstdio>
#include <cstring>
#include <istream>
#include <ostream>
#include <vector>

namespace RevisionEngine
{

ChunkLoader::ChunkLoader(const std::filesystem::path& file, bool flag) : savesDirectory(file), mode(flag)
{
}

Chunk* ChunkLoader::loadChunk(World* world, int i, int j)
{
    std::istream* in = RegionFileCache::getChunkInputStream(savesDirectory, i, j);
    if (in == nullptr)
    {
        return nullptr;
    }

    nbt::NBTTagCompound* nbt = nbt::CompressedStreamTools::read(*in);
    delete in;

    if (nbt == nullptr)
    {
        return nullptr;
    }
    if (!nbt->hasKey("Level"))
    {
        std::printf("Chunk file at %d,%d is missing level data, skipping\n", i, j);
        delete nbt;
        return nullptr;
    }
    nbt::NBTTagCompound* level = nbt->getCompoundTag("Level");
    if (level == nullptr || !level->hasKey("Blocks"))
    {
        std::printf("Chunk file at %d,%d is missing block data, skipping\n", i, j);
        delete nbt;
        return nullptr;
    }

    Chunk* chunk = loadChunkIntoWorldFromCompound(world, level);
    if (chunk == nullptr)
    {
        delete nbt;
        return nullptr;
    }

    if (!chunk->isAtLocation(i, j))
    {
        std::printf("Chunk file at %d,%d is in the wrong location; relocating. " "(Expected %d, %d, got %d, %d)\n", i, j, i, j, chunk->xPosition, chunk->zPosition);
        std::printf("Chunk file at %d,%d is in the wrong location; relocating. " "(Expected %d, %d, got %d, %d)\n", i, j, i, j, chunk->xPosition, chunk->zPosition);
        // Re-load with corrected position.
        level->setInteger("xPos", i);
        level->setInteger("zPos", j);
        delete chunk;
        chunk = loadChunkIntoWorldFromCompound(world, level);
    }
    if (chunk != nullptr)
    {
        chunk->removeUnknownBlocks();
    }
    delete nbt;
    return chunk;
}

void ChunkLoader::saveChunk(World* world, Chunk* chunk)
{
    world->checkSessionLock();

    nbt::NBTTagCompound* nbt = new nbt::NBTTagCompound();
    nbt::NBTTagCompound* level = new nbt::NBTTagCompound();
    nbt->setTag("Level", level);
    storeChunkInCompound(chunk, world, level);

    ChunkCoordIntPair coords(chunk->xPosition, chunk->zPosition);
    ChunkDataOutputStream* out = RegionFileCache::getChunkOutputStream(savesDirectory, coords.chunkXPos, coords.chunkZPos);
    if (out != nullptr)
    {
        nbt::CompressedStreamTools::writeTo(*nbt, *out);
        out->flush();
        delete out;
    }
    delete nbt;
}

void ChunkLoader::saveExtraChunkData(World*, Chunk*)
{
}

void ChunkLoader::func_814_a()
{
}

void ChunkLoader::saveExtraData()
{
}

void ChunkLoader::storeChunkInCompound(Chunk* chunk, World* world, nbt::NBTTagCompound* nbt)
{
    world->checkSessionLock();

    nbt->setInteger("xPos", chunk->xPosition);
    nbt->setInteger("zPos", chunk->zPosition);
    nbt->setLong("LastUpdate", world->getWorldTime());

    // Block IDs — Chunk.blocks is a raw uint8_t* of size 256 * worldHeight.
    // Nibble arrays (Data, SkyLight, BlockLight) are half that size.
    int totalBlocks = 256 * world->worldHeight;
    int nibbleSize = totalBlocks / 2;
    {
        std::vector<std::uint8_t> blocksVec(chunk->blocks, chunk->blocks + totalBlocks);
        nbt->setByteArray("Blocks", std::move(blocksVec));
    }

    // Data nibbles (block metadata).
    if (chunk->data != nullptr && chunk->data->data != nullptr)
    {
        std::vector<std::uint8_t> dataVec(chunk->data->data, chunk->data->data + nibbleSize);
        nbt->setByteArray("Data", std::move(dataVec));
    }

    // Sky light.
    if (chunk->skylightMap != nullptr && chunk->skylightMap->data != nullptr)
    {
        std::vector<std::uint8_t> slVec(chunk->skylightMap->data, chunk->skylightMap->data + nibbleSize);
        nbt->setByteArray("SkyLight", std::move(slVec));
    }

    // Block light.
    if (chunk->blocklightMap != nullptr && chunk->blocklightMap->data != nullptr)
    {
        std::vector<std::uint8_t> blVec(chunk->blocklightMap->data, chunk->blocklightMap->data + nibbleSize);
        nbt->setByteArray("BlockLight", std::move(blVec));
    }

    // Height map.
    if (chunk->heightMap != nullptr)
    {
        std::vector<std::uint8_t> hmVec(chunk->heightMap, chunk->heightMap + 256);
        nbt->setByteArray("HeightMap", std::move(hmVec));
    }

    nbt->setBoolean("TerrainPopulated", chunk->isTerrainPopulated);

    // Entities.
    chunk->hasEntities = false;
    nbt::NBTTagList* entityList = new nbt::NBTTagList();
    for (int i = 0; i < static_cast<int>(chunk->entities.size()); i++)
    {
        for (Entity* entity : chunk->entities[i])
        {
            chunk->hasEntities = true;
            nbt::NBTTagCompound* entityNbt = new nbt::NBTTagCompound();
            if (entity->addEntityID(entityNbt))
            {
                entityList->setTag(entityNbt);
            }
            else
            {
                delete entityNbt;
            }
        }
    }
    nbt->setTag("Entities", entityList);

    // Tile entities.
    nbt::NBTTagList* tileEntityList = new nbt::NBTTagList();
    for (auto& [pos, tileEntity] : chunk->chunkTileEntityMap)
    {
        nbt::NBTTagCompound* teNbt = new nbt::NBTTagCompound();
        tileEntity->writeToNBT(teNbt);
        tileEntityList->setTag(teNbt);
    }
    nbt->setTag("TileEntities", tileEntityList);

    // Pending tile ticks.
    std::vector<NextTickListEntry*>* tickList = world->func_41081_a(chunk, false);
    if (tickList != nullptr && !tickList->empty())
    {
        std::int64_t worldTime = world->getWorldTime();
        nbt::NBTTagList* tickTagList = new nbt::NBTTagList();
        for (NextTickListEntry* entry : *tickList)
        {
            nbt::NBTTagCompound* tickNbt = new nbt::NBTTagCompound();
            tickNbt->setInteger("i", entry->blockID);
            tickNbt->setInteger("x", entry->xCoord);
            tickNbt->setInteger("y", entry->yCoord);
            tickNbt->setInteger("z", entry->zCoord);
            tickNbt->setInteger("t", static_cast<int>(entry->scheduledTime - worldTime));
            tickTagList->setTag(tickNbt);
        }
        nbt->setTag("TileTicks", tickTagList);
        delete tickList;
    }
}

Chunk* ChunkLoader::loadChunkIntoWorldFromCompound(World* world, nbt::NBTTagCompound* nbt)
{
    int i = nbt->getInteger("xPos");
    int j = nbt->getInteger("zPos");
    int totalBlocks = 256 * world->worldHeight;
    int nibbleSize = totalBlocks / 2;

    // Block IDs — allocate a copy for the Chunk constructor (which takes
    // ownership of the pointer).
    std::uint8_t* blocksArr = nullptr;
    {
        std::vector<std::uint8_t> blocksVec = nbt->getByteArray("Blocks");
        if (static_cast<int>(blocksVec.size()) >= totalBlocks)
        {
            blocksArr = new std::uint8_t[totalBlocks];
            std::memcpy(blocksArr, blocksVec.data(), totalBlocks);
        }
        else
        {
            blocksArr = new std::uint8_t[totalBlocks]();
        }
    }

    // Use the Chunk(World*, uint8_t*, int, int) constructor which sets
    // ownsBlocks = true and allocates default data/skylight/blocklight.
    Chunk* chunk = new Chunk(world, blocksArr, i, j);

    // Data nibbles (block metadata).
    {
        std::vector<std::uint8_t> dataVec = nbt->getByteArray("Data");
        delete chunk->data;
        if (static_cast<int>(dataVec.size()) >= nibbleSize)
        {
            std::uint8_t* arr = new std::uint8_t[nibbleSize];
            std::memcpy(arr, dataVec.data(), nibbleSize);
            chunk->data = new NibbleArray(arr, world->heightShift);
        }
        else
        {
            chunk->data = new NibbleArray(totalBlocks, world->heightShift);
        }
        if (!chunk->data->isValid())
        {
            delete chunk->data;
            chunk->data = new NibbleArray(totalBlocks, world->heightShift);
        }
    }

    // Sky light.
    {
        std::vector<std::uint8_t> slVec = nbt->getByteArray("SkyLight");
        delete chunk->skylightMap;
        if (static_cast<int>(slVec.size()) >= nibbleSize)
        {
            std::uint8_t* arr = new std::uint8_t[nibbleSize];
            std::memcpy(arr, slVec.data(), nibbleSize);
            chunk->skylightMap = new NibbleArray(arr, world->heightShift);
        }
        else
        {
            chunk->skylightMap = nullptr;
        }
        if (chunk->skylightMap == nullptr || !chunk->skylightMap->isValid())
        {
            // Heightmap + sky light are invalid; regenerate.
            delete chunk->heightMap;
            chunk->heightMap = new std::uint8_t[256]();
            delete chunk->skylightMap;
            chunk->skylightMap = new NibbleArray(totalBlocks, world->heightShift);
            chunk->generateSkylightMap();
        }
    }

    // Block light.
    {
        std::vector<std::uint8_t> blVec = nbt->getByteArray("BlockLight");
        delete chunk->blocklightMap;
        if (static_cast<int>(blVec.size()) >= nibbleSize)
        {
            std::uint8_t* arr = new std::uint8_t[nibbleSize];
            std::memcpy(arr, blVec.data(), nibbleSize);
            chunk->blocklightMap = new NibbleArray(arr, world->heightShift);
        }
        else
        {
            chunk->blocklightMap = nullptr;
        }
        if (chunk->blocklightMap == nullptr || !chunk->blocklightMap->isValid())
        {
            delete chunk->blocklightMap;
            chunk->blocklightMap = new NibbleArray(totalBlocks, world->heightShift);
            chunk->func_1014_a();
        }
    }

    // Height map.
    {
        std::vector<std::uint8_t> hmVec = nbt->getByteArray("HeightMap");
        if (static_cast<int>(hmVec.size()) >= 256)
        {
            delete[] chunk->heightMap;
            chunk->heightMap = new std::uint8_t[256];
            std::memcpy(chunk->heightMap, hmVec.data(), 256);
        }
    }

    // Terrain populated flag.
    chunk->isTerrainPopulated = nbt->getBoolean("TerrainPopulated");

    // Entities.
    nbt::NBTTagList* entityTagList = nbt->getTagList("Entities");
    if (entityTagList != nullptr)
    {
        for (int k = 0; k < entityTagList->tagCount(); k++)
        {
            nbt::NBTTagCompound* entityNbt = static_cast<nbt::NBTTagCompound*>(entityTagList->tagAt(k));
            Entity* entity = EntityList::createEntityFromNBT(entityNbt, world);
            if (entity != nullptr)
            {
                chunk->hasEntities = true;
                chunk->addEntity(entity);
            }
        }
    }

    // Tile entities.
    nbt::NBTTagList* teTagList = nbt->getTagList("TileEntities");
    if (teTagList != nullptr)
    {
        for (int l = 0; l < teTagList->tagCount(); l++)
        {
            nbt::NBTTagCompound* teNbt = static_cast<nbt::NBTTagCompound*>(teTagList->tagAt(l));
            TileEntity* tileentity = TileEntity::createAndLoadEntity(teNbt);
            if (tileentity != nullptr)
            {
                chunk->addTileEntity(tileentity);
            }
        }
    }

    // Pending tile ticks.
    if (nbt->hasKey("TileTicks"))
    {
        nbt::NBTTagList* tickTagList = nbt->getTagList("TileTicks");
        if (tickTagList != nullptr)
        {
            for (int i1 = 0; i1 < tickTagList->tagCount(); i1++)
            {
                nbt::NBTTagCompound* tickNbt =
                    static_cast<nbt::NBTTagCompound*>(tickTagList->tagAt(i1));
                world->func_41083_e(tickNbt->getInteger("x"), tickNbt->getInteger("y"), tickNbt->getInteger("z"), tickNbt->getInteger("i"), tickNbt->getInteger("t"));
            }
        }
    }

    return chunk;
}

} // namespace RevisionEngine

