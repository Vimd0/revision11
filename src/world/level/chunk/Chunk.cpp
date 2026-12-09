#include "world/level/chunk/Chunk.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockContainer.h"
#include "world/level/chunk/ChunkBlockMap.h"
#include "world/entity/Entity.h"
#include "world/level/IChunkProvider.h"
#include "world/level/material/Material.h"
#include "world/level/chunk/NibbleArray.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace RevisionEngine
{

bool Chunk::isLit = false;

Chunk::Chunk(World* world, int i, int j) : blocks(nullptr), precipitationHeightMap(new int[256]()), updateSkylightColumns(new bool[256]()), isChunkLoaded(false), worldObj(world), data(nullptr), skylightMap(nullptr), blocklightMap(nullptr), heightMap(new std::uint8_t[256]()), lowestBlockHeight(0), xPosition(i), zPosition(j), chunkTileEntityMap(), entities(), isTerrainPopulated(false), isModified(false), neverSave(false), hasEntities(false), lastSaveTime(0), field_35846_u(false), field_40741_v(false), ownsBlocks(false)
{
    entities.resize(world->worldHeight / 16);
    std::fill(precipitationHeightMap, precipitationHeightMap + 256, -999);
}

Chunk::Chunk(World* world, std::uint8_t* abyte0, int i, int j) : Chunk(world, i, j)
{
    blocks = abyte0;
    ownsBlocks = true;
    data = new NibbleArray(256 * world->worldHeight, world->heightShift);
    skylightMap = new NibbleArray(256 * world->worldHeight, world->heightShift);
    blocklightMap = new NibbleArray(256 * world->worldHeight, world->heightShift);
}

Chunk::~Chunk()
{
    delete data;
    delete skylightMap;
    delete blocklightMap;
    if (ownsBlocks)
    {
        delete[] blocks;
    }
    delete[] precipitationHeightMap;
    delete[] updateSkylightColumns;
    delete[] heightMap;
}

bool Chunk::isAtLocation(int i, int j)
{
    return i == xPosition && j == zPosition;
}

int Chunk::getHeightValue(int i, int j)
{
    return heightMap[j << 4 | i] & 0xff;
}

void Chunk::func_1014_a()
{
}

void Chunk::generateHeightMap()
{
    int i = worldObj->worldHeight - 1;
    for (int j = 0; j < 16; j++)
    {
        for (int k = 0; k < 16; k++)
        {
            precipitationHeightMap[j + (k << 4)] = -999;
            int l = worldObj->worldHeight - 1;
            for (int i1 = j << worldObj->xShift | k << worldObj->heightShift; l > 0 && Block::lightOpacity[blocks[(i1 + l) - 1] & 0xff] == 0; l--)
            {
            }
            heightMap[k << 4 | j] = (std::uint8_t)l;
            if (l < i)
            {
                i = l;
            }
        }
    }
    lowestBlockHeight = i;
    isModified = true;
}

void Chunk::generateSkylightMap()
{
    int i = worldObj->worldHeight - 1;
    for (int j = 0; j < 16; j++)
    {
        for (int l = 0; l < 16; l++)
        {
            int j1 = worldObj->worldHeight - 1;
            int k1;
            for (k1 = j << worldObj->xShift | l << worldObj->heightShift; j1 > 0 && Block::lightOpacity[blocks[(k1 + j1) - 1] & 0xff] == 0; j1--)
            {
            }
            heightMap[l << 4 | j] = (std::uint8_t)j1;
            if (j1 < i)
            {
                i = j1;
            }
            if (worldObj->worldProvider->hasNoSky)
            {
                continue;
            }
            int l1 = 15;
            int i2 = worldObj->worldHeight - 1;
            do
            {
                l1 -= Block::lightOpacity[blocks[k1 + i2] & 0xff];
                if (l1 > 0)
                {
                    skylightMap->setNibble(j, i2, l, l1);
                }
            } while (--i2 > 0 && l1 > 0);
        }
    }
    lowestBlockHeight = i;
    for (int k = 0; k < 16; k++)
    {
        for (int i1 = 0; i1 < 16; i1++)
        {
            propagateSkylightOcclusion(k, i1);
        }
    }
    isModified = true;
}

void Chunk::func_4143_d()
{
}

void Chunk::propagateSkylightOcclusion(int i, int j)
{
    updateSkylightColumns[i + j * 16] = true;
    field_40741_v = true;
}

void Chunk::updateSkylight_do()
{
    // Console: an empty chunk's heightmap is all zero, so its column heights 
    // must never be used to decide where to relight - that would light fake areas against real terrain.
    if (isEmpty())
    {
        return;
    }
    if (worldObj->doChunksNearChunkExist(xPosition * 16 + 8, worldObj->worldHeight / 2, zPosition * 16 + 8, 16))
    {
        for (int i = 0; i < 16; i++)
        {
            for (int j = 0; j < 16; j++)
            {
                if (!updateSkylightColumns[i + j * 16])
                {
                    continue;
                }
                updateSkylightColumns[i + j * 16] = false;
                int k = getHeightValue(i, j);
                int l = xPosition * 16 + i;
                int i1 = zPosition * 16 + j;
                // Console: columns beyond the edge of a finite world have no terrain,
                // so they report a height of 0. Using them here would fake a area
                // from y=0 up to the terrain height and relight the whole column 
                // once per block change, which stalls the game whenever a block is
                // placed near the border. Only in-world neighbours take part.
                int j1 = k;
                if (worldObj->isWithinWorldBounds(l - 1, i1))
                {
                    int k1 = worldObj->getHeightValue(l - 1, i1);
                    if (k1 < j1)
                    {
                        j1 = k1;
                    }
                }
                if (worldObj->isWithinWorldBounds(l + 1, i1))
                {
                    int k1 = worldObj->getHeightValue(l + 1, i1);
                    if (k1 < j1)
                    {
                        j1 = k1;
                    }
                }
                if (worldObj->isWithinWorldBounds(l, i1 - 1))
                {
                    int k1 = worldObj->getHeightValue(l, i1 - 1);
                    if (k1 < j1)
                    {
                        j1 = k1;
                    }
                }
                if (worldObj->isWithinWorldBounds(l, i1 + 1))
                {
                    int k1 = worldObj->getHeightValue(l, i1 + 1);
                    if (k1 < j1)
                    {
                        j1 = k1;
                    }
                }
                checkSkylightNeighborHeight(l, i1, j1);
                if (worldObj->isWithinWorldBounds(l - 1, i1))
                {
                    checkSkylightNeighborHeight(l - 1, i1, k);
                }
                if (worldObj->isWithinWorldBounds(l + 1, i1))
                {
                    checkSkylightNeighborHeight(l + 1, i1, k);
                }
                if (worldObj->isWithinWorldBounds(l, i1 - 1))
                {
                    checkSkylightNeighborHeight(l, i1 - 1, k);
                }
                if (worldObj->isWithinWorldBounds(l, i1 + 1))
                {
                    checkSkylightNeighborHeight(l, i1 + 1, k);
                }
                field_40741_v = false;
            }
        }
    }
}

void Chunk::checkSkylightNeighborHeight(int i, int j, int k)
{
    int l = worldObj->getHeightValue(i, j);
    if (l > k)
    {
        updateSkylightNeighborHeight(i, j, k, l + 1);
    }
    else if (l < k)
    {
        updateSkylightNeighborHeight(i, j, l, k + 1);
    }
}

void Chunk::updateSkylightNeighborHeight(int i, int j, int k, int l)
{
    // Columns outside a finite world carry no terrain;
    // relighting them would walk the whole y range for nothing.
    if (l > k && worldObj->isWithinWorldBounds(i, j) &&
        worldObj->doChunksNearChunkExist(i, worldObj->worldHeight / 2, j, 16))
    {
        for (int i1 = k; i1 < l; i1++)
        {
            worldObj->updateLightByType(EnumSkyBlock::Sky, i, i1, j);
        }
        isModified = true;
    }
}

void Chunk::relightBlock(int i, int j, int k)
{
    int l = heightMap[k << 4 | i] & 0xff;
    int i1 = l;
    if (j > l)
    {
        i1 = j;
    }
    for (int j1 = i << worldObj->xShift | k << worldObj->heightShift; i1 > 0 && Block::lightOpacity[blocks[(j1 + i1) - 1] & 0xff] == 0; i1--)
    {
    }
    if (i1 == l)
    {
        return;
    }
    worldObj->markBlocksDirtyVertical(i, k, i1, l);
    heightMap[k << 4 | i] = (std::uint8_t)i1;
    if (i1 < lowestBlockHeight)
    {
        lowestBlockHeight = i1;
    }
    else
    {
        int k1 = worldObj->worldHeight - 1;
        for (int i2 = 0; i2 < 16; i2++)
        {
            for (int k2 = 0; k2 < 16; k2++)
            {
                if ((heightMap[k2 << 4 | i2] & 0xff) < k1)
                {
                    k1 = heightMap[k2 << 4 | i2] & 0xff;
                }
            }
        }
        lowestBlockHeight = k1;
    }
    int l1 = xPosition * 16 + i;
    int j2 = zPosition * 16 + k;
    if (!worldObj->worldProvider->hasNoSky)
    {
        if (i1 < l)
        {
            for (int l2 = i1; l2 < l; l2++)
            {
                skylightMap->setNibble(i, l2, k, 15);
            }
        }
        else
        {
            for (int i3 = l; i3 < i1; i3++)
            {
                skylightMap->setNibble(i, i3, k, 0);
            }
        }
        for (int j3 = 15; i1 > 0 && j3 > 0;)
        {
            i1--;
            int k3 = Block::lightOpacity[getBlockID(i, i1, k)];
            if (k3 == 0)
            {
                k3 = 1;
            }
            j3 -= k3;
            if (j3 < 0)
            {
                j3 = 0;
            }
            skylightMap->setNibble(i, i1, k, j3);
        }
    }
    std::uint8_t byte0 = heightMap[k << 4 | i];
    int l3 = l;
    int i4 = byte0;
    if (i4 < l3)
    {
        int j4 = l3;
        l3 = i4;
        i4 = j4;
    }
    if (!worldObj->worldProvider->hasNoSky)
    {
        updateSkylightNeighborHeight(l1 - 1, j2, l3, i4);
        updateSkylightNeighborHeight(l1 + 1, j2, l3, i4);
        updateSkylightNeighborHeight(l1, j2 - 1, l3, i4);
        updateSkylightNeighborHeight(l1, j2 + 1, l3, i4);
        updateSkylightNeighborHeight(l1, j2, l3, i4);
    }
    isModified = true;
}

int Chunk::getBlockID(int i, int j, int k)
{
    return blocks[i << worldObj->xShift | k << worldObj->heightShift | j] & 0xff;
}

bool Chunk::setBlockIDWithMetadata(int i, int j, int k, int l, int i1)
{
    std::uint8_t byte0 = (std::uint8_t)l;
    int j1 = k << 4 | i;
    if (j >= precipitationHeightMap[j1] - 1)
    {
        precipitationHeightMap[j1] = -999;
    }
    int k1 = heightMap[k << 4 | i] & 0xff;
    int l1 = blocks[i << worldObj->xShift | k << worldObj->heightShift | j] & 0xff;
    if (l1 == l && data->getNibble(i, j, k) == i1)
    {
        return false;
    }
    int i2 = xPosition * 16 + i;
    int j2 = zPosition * 16 + k;
    blocks[i << worldObj->xShift | k << worldObj->heightShift | j] = byte0;
    if (l1 != 0)
    {
        if (!worldObj->multiplayerWorld)
        {
            Block::blocksList[l1]->onBlockRemoval(worldObj, i2, j, j2);
        }
        else if (dynamic_cast<BlockContainer*>(Block::blocksList[l1]) != nullptr && l1 != l)
        {
            worldObj->removeBlockTileEntity(i2, j, j2);
        }
    }
    data->setNibble(i, j, k, i1);
    if (!worldObj->worldProvider->hasNoSky)
    {
        if (Block::lightOpacity[byte0] != 0)
        {
            if (j >= k1)
            {
                relightBlock(i, j + 1, k);
            }
        }
        else if (j == k1 - 1)
        {
            relightBlock(i, j, k);
        }
        worldObj->scheduleLightingUpdate(EnumSkyBlock::Sky, i2, j, j2, i2, j, j2);
    }
    worldObj->scheduleLightingUpdate(EnumSkyBlock::Block, i2, j, j2, i2, j, j2);
    propagateSkylightOcclusion(i, k);
    data->setNibble(i, j, k, i1);
    if (l != 0)
    {
        if (!worldObj->multiplayerWorld)
        {
            Block::blocksList[l]->onBlockAdded(worldObj, i2, j, j2);
        }
        if (dynamic_cast<BlockContainer*>(Block::blocksList[l]) != nullptr)
        {
            TileEntity* tileentity = getChunkBlockTileEntity(i, j, k);
            if (tileentity == nullptr)
            {
                tileentity = static_cast<BlockContainer*>(Block::blocksList[l])->getBlockEntity();
                worldObj->setBlockTileEntity(i2, j, j2, tileentity);
            }
            if (tileentity != nullptr)
            {
                tileentity->updateContainingBlockInfo();
            }
        }
    }
    else if (l1 > 0 && dynamic_cast<BlockContainer*>(Block::blocksList[l1]) != nullptr)
    {
        TileEntity* tileentity1 = getChunkBlockTileEntity(i, j, k);
        if (tileentity1 != nullptr)
        {
            tileentity1->updateContainingBlockInfo();
        }
    }
    isModified = true;
    return true;
}

bool Chunk::setBlockID(int i, int j, int k, int l)
{
    std::uint8_t byte0 = (std::uint8_t)l;
    int i1 = k << 4 | i;
    if (j >= precipitationHeightMap[i1] - 1)
    {
        precipitationHeightMap[i1] = -999;
    }
    int j1 = heightMap[i1] & 0xff;
    int k1 = blocks[i << worldObj->xShift | k << worldObj->heightShift | j] & 0xff;
    if (k1 == l)
    {
        return false;
    }
    int l1 = xPosition * 16 + i;
    int i2 = zPosition * 16 + k;
    blocks[i << worldObj->xShift | k << worldObj->heightShift | j] = byte0;
    if (k1 != 0)
    {
        Block::blocksList[k1]->onBlockRemoval(worldObj, l1, j, i2);
    }
    data->setNibble(i, j, k, 0);
    if (Block::lightOpacity[byte0] != 0)
    {
        if (j >= j1)
        {
            relightBlock(i, j + 1, k);
        }
    }
    else if (j == j1 - 1)
    {
        relightBlock(i, j, k);
    }
    worldObj->scheduleLightingUpdate(EnumSkyBlock::Sky, l1, j, i2, l1, j, i2);
    worldObj->scheduleLightingUpdate(EnumSkyBlock::Block, l1, j, i2, l1, j, i2);
    propagateSkylightOcclusion(i, k);
    if (l != 0)
    {
        if (!worldObj->multiplayerWorld)
        {
            Block::blocksList[l]->onBlockAdded(worldObj, l1, j, i2);
        }
        if (l > 0 && dynamic_cast<BlockContainer*>(Block::blocksList[l]) != nullptr)
        {
            TileEntity* tileentity = getChunkBlockTileEntity(i, j, k);
            if (tileentity == nullptr)
            {
                tileentity = static_cast<BlockContainer*>(Block::blocksList[l])->getBlockEntity();
                worldObj->setBlockTileEntity(l1, j, i2, tileentity);
            }
            if (tileentity != nullptr)
            {
                tileentity->updateContainingBlockInfo();
            }
        }
    }
    else if (k1 > 0 && dynamic_cast<BlockContainer*>(Block::blocksList[k1]) != nullptr)
    {
        TileEntity* tileentity1 = getChunkBlockTileEntity(i, j, k);
        if (tileentity1 != nullptr)
        {
            tileentity1->updateContainingBlockInfo();
        }
    }
    isModified = true;
    return true;
}

int Chunk::getBlockMetadata(int i, int j, int k)
{
    return data->getNibble(i, j, k);
}

bool Chunk::setBlockMetadata(int i, int j, int k, int l)
{
    isModified = true;
    int i1 = data->getNibble(i, j, k);
    if (i1 == l)
    {
        return false;
    }
    data->setNibble(i, j, k, l);
    int j1 = getBlockID(i, j, k);
    if (j1 > 0 && dynamic_cast<BlockContainer*>(Block::blocksList[j1]) != nullptr)
    {
        TileEntity* tileentity = getChunkBlockTileEntity(i, j, k);
        if (tileentity != nullptr)
        {
            tileentity->updateContainingBlockInfo();
            tileentity->blockMetadata = l;
        }
    }
    return true;
}

int Chunk::getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    if (enumskyblock == EnumSkyBlock::Sky)
    {
        if (skylightMap == nullptr) return 0;
        return skylightMap->getNibble(i, j, k);
    }
    if (enumskyblock == EnumSkyBlock::Block)
    {
        if (blocklightMap == nullptr) return 0;
        return blocklightMap->getNibble(i, j, k);
    }
    else
    {
        return 0;
    }
}

void Chunk::setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l)
{
    isModified = true;
    if (enumskyblock == EnumSkyBlock::Sky)
    {
        if (!worldObj->worldProvider->hasNoSky)
        {
            if (skylightMap != nullptr)
            {
                skylightMap->setNibble(i, j, k, l);
            }
        }
    }
    else if (enumskyblock == EnumSkyBlock::Block)
    {
        if (blocklightMap != nullptr)
        {
            blocklightMap->setNibble(i, j, k, l);
        }
    }
    else
    {
        return;
    }
}

int Chunk::getBlockLightValue(int i, int j, int k, int l)
{
    int i1 = 0;
    if (!worldObj->worldProvider->hasNoSky && skylightMap != nullptr)
    {
        i1 = skylightMap->getNibble(i, j, k);
    }
    if (i1 > 0)
    {
        isLit = true;
    }
    i1 -= l;
    int j1 = blocklightMap != nullptr ? blocklightMap->getNibble(i, j, k) : 0;
    if (j1 > i1)
    {
        i1 = j1;
    }
    return i1;
}

void Chunk::addEntity(Entity* entity)
{
    hasEntities = true;
    int i = RevisionEngine::util::MathHelper::floor_double(entity->posX / 16.0);
    int j = RevisionEngine::util::MathHelper::floor_double(entity->posZ / 16.0);
    if (i != xPosition || j != zPosition)
    {
        std::printf("Wrong location! %s\n", entity->getEntityString().c_str());
    }
    int k = RevisionEngine::util::MathHelper::floor_double(entity->posY / 16.0);
    if (k < 0)
    {
        k = 0;
    }
    if (k >= static_cast<int>(entities.size()))
    {
        k = static_cast<int>(entities.size()) - 1;
    }
    entity->addedToChunk = true;
    entity->chunkCoordX = xPosition;
    entity->chunkCoordY = k;
    entity->chunkCoordZ = zPosition;
    entities[k].push_back(entity);
}

void Chunk::removeEntity(Entity* entity)
{
    removeEntityAtIndex(entity, entity->chunkCoordY);
}

void Chunk::removeEntityAtIndex(Entity* entity, int i)
{
    if (i < 0)
    {
        i = 0;
    }
    if (i >= static_cast<int>(entities.size()))
    {
        i = static_cast<int>(entities.size()) - 1;
    }
    auto& bucket = entities[i];
    auto it = std::find(bucket.begin(), bucket.end(), entity);
    if (it != bucket.end())
    {
        bucket.erase(it);
    }
}

bool Chunk::canBlockSeeTheSky(int i, int j, int k)
{
    return j >= (heightMap[k << 4 | i] & 0xff);
}

TileEntity* Chunk::getChunkBlockTileEntity(int i, int j, int k)
{
    ChunkPosition chunkposition(i, j, k);
    TileEntity* tileentity = nullptr;
    {
        auto it = chunkTileEntityMap.find(chunkposition);
        if (it != chunkTileEntityMap.end())
        {
            tileentity = it->second;
        }
    }
    if (tileentity == nullptr)
    {
        int l = getBlockID(i, j, k);
        if (!Block::isBlockContainer[l])
        {
            return nullptr;
        }
        if (tileentity == nullptr)
        {
            tileentity = static_cast<BlockContainer*>(Block::blocksList[l])->getBlockEntity();
            worldObj->setBlockTileEntity(xPosition * 16 + i, j, zPosition * 16 + k, tileentity);
        }
        auto it = chunkTileEntityMap.find(chunkposition);
        if (it != chunkTileEntityMap.end())
        {
            tileentity = it->second;
        }
        else
        {
            tileentity = nullptr;
        }
    }
    if (tileentity != nullptr && tileentity->isInvalid())
    {
        chunkTileEntityMap.erase(chunkposition);
        return nullptr;
    }
    else
    {
        return tileentity;
    }
}

void Chunk::addTileEntity(TileEntity* tileentity)
{
    int i = tileentity->xCoord - xPosition * 16;
    int j = tileentity->yCoord;
    int k = tileentity->zCoord - zPosition * 16;
    setChunkBlockTileEntity(i, j, k, tileentity);
    if (isChunkLoaded)
    {
        worldObj->loadedTileEntityList.push_back(tileentity);
        worldObj->registerTileEntity(tileentity);
    }
}

void Chunk::setChunkBlockTileEntity(int i, int j, int k, TileEntity* tileentity)
{
    ChunkPosition chunkposition(i, j, k);
    tileentity->worldObj = worldObj;
    tileentity->xCoord = xPosition * 16 + i;
    tileentity->yCoord = j;
    tileentity->zCoord = zPosition * 16 + k;
    if (getBlockID(i, j, k) == 0 || dynamic_cast<BlockContainer*>(Block::blocksList[getBlockID(i, j, k)]) == nullptr)
    {
        return;
    }
    else
    {
        tileentity->validate();
        chunkTileEntityMap[chunkposition] = tileentity;
        return;
    }
}

void Chunk::removeChunkBlockTileEntity(int i, int j, int k)
{
    ChunkPosition chunkposition(i, j, k);
    if (isChunkLoaded)
    {
        auto it = chunkTileEntityMap.find(chunkposition);
        if (it != chunkTileEntityMap.end())
        {
            TileEntity* tileentity = it->second;
            chunkTileEntityMap.erase(it);
            if (tileentity != nullptr)
            {
                tileentity->invalidate();
            }
        }
    }
}

void Chunk::onChunkLoad()
{
    if (isChunkLoaded)
    {
        // Re-loading a chunk that is still in the world would append its
        // entity buckets to the world's loaded list a second time.
        return;
    }
    isChunkLoaded = true;
    std::vector<TileEntity*> tileentities;
    tileentities.reserve(chunkTileEntityMap.size());
    for (auto& entry : chunkTileEntityMap)
    {
        tileentities.push_back(entry.second);
    }
    worldObj->addTileEntity(tileentities);
    for (size_t i = 0; i < entities.size(); i++)
    {
        worldObj->addLoadedEntities(entities[i]);
    }
}

void Chunk::onChunkUnload()
{
    isChunkLoaded = false;
    for (auto& entry : chunkTileEntityMap)
    {
        worldObj->markEntityForDespawn(entry.second);
    }
    for (size_t i = 0; i < entities.size(); i++)
    {
        worldObj->unloadEntities(entities[i]);
    }
}

void Chunk::setChunkModified()
{
    isModified = true;
}

void Chunk::getEntitiesWithinAABBForEntity(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<Entity*>& list)
{
    int i = RevisionEngine::util::MathHelper::floor_double((axisalignedbb->minY - 2.0) / 16.0);
    int j = RevisionEngine::util::MathHelper::floor_double((axisalignedbb->maxY + 2.0) / 16.0);
    if (i < 0)
    {
        i = 0;
    }
    if (j >= static_cast<int>(entities.size()))
    {
        j = static_cast<int>(entities.size()) - 1;
    }
    for (int k = i; k <= j; k++)
    {
        std::vector<Entity*>& list1 = entities[k];
        for (size_t l = 0; l < list1.size(); l++)
        {
            Entity* entity1 = list1[l];
            if (entity1 == entity || !entity1->boundingBox->intersectsWith(*axisalignedbb))
            {
                continue;
            }
            list.push_back(entity1);
            Entity** aentity = entity1->getParts();
            if (aentity == nullptr)
            {
                continue;
            }
            for (int i1 = 0; aentity[i1] != nullptr; i1++)
            {
                Entity* entity2 = aentity[i1];
                if (entity2 != entity && entity2->boundingBox->intersectsWith(*axisalignedbb))
                {
                    list.push_back(entity2);
                }
            }
        }
    }
}

bool Chunk::needsSaving(bool flag)
{
    if (neverSave)
    {
        return false;
    }
    if (flag)
    {
        if (hasEntities && worldObj->getWorldTime() != lastSaveTime)
        {
            return true;
        }
    }
    else if (hasEntities && worldObj->getWorldTime() >= lastSaveTime + 600L)
    {
        return true;
    }
    return isModified;
}

int Chunk::setChunkData(std::uint8_t* abyte0, int i, int j, int k, int l, int i1, int j1, int k1)
{
    for (int l1 = i; l1 < l; l1++)
    {
        for (int l2 = k; l2 < j1; l2++)
        {
            int l3 = l1 << worldObj->xShift | l2 << worldObj->heightShift | j;
            int l4 = i1 - j;
            std::memcpy(blocks + l3, abyte0 + k1, l4);
            k1 += l4;
        }
    }
    generateHeightMap();
    for (int i2 = i; i2 < l; i2++)
    {
        for (int i3 = k; i3 < j1; i3++)
        {
            int i4 = (i2 << worldObj->xShift | i3 << worldObj->heightShift | j) >> 1;
            int i5 = (i1 - j) / 2;
            std::memcpy(data->data + i4, abyte0 + k1, i5);
            k1 += i5;
        }
    }
    for (int j2 = i; j2 < l; j2++)
    {
        for (int j3 = k; j3 < j1; j3++)
        {
            int j4 = (j2 << worldObj->xShift | j3 << worldObj->heightShift | j) >> 1;
            int j5 = (i1 - j) / 2;
            std::memcpy(blocklightMap->data + j4, abyte0 + k1, j5);
            k1 += j5;
        }
    }
    for (int k2 = i; k2 < l; k2++)
    {
        for (int k3 = k; k3 < j1; k3++)
        {
            int k4 = (k2 << worldObj->xShift | k3 << worldObj->heightShift | j) >> 1;
            int k5 = (i1 - j) / 2;
            std::memcpy(skylightMap->data + k4, abyte0 + k1, k5);
            k1 += k5;
        }
    }
    for (auto& entry : chunkTileEntityMap)
    {
        entry.second->updateContainingBlockInfo();
    }
    return k1;
}

RevisionEngine::util::Random* Chunk::getRandomWithSeed(long l)
{
    const std::uint32_t xx = static_cast<std::uint32_t>(xPosition);
    const std::uint32_t zz = static_cast<std::uint32_t>(zPosition);
    std::int64_t seed = worldObj->getWorldSeed() + static_cast<std::int64_t>(static_cast<std::int32_t>(xx * xx * 0x4c1906u)) + static_cast<std::int64_t>(static_cast<std::int32_t>(xx * 0x5ac0dbu)) + static_cast<std::int64_t>(static_cast<std::int32_t>(zz * zz)) * 0x4307a7LL + static_cast<std::int64_t>(static_cast<std::int32_t>(zz * 0x5f24fu));
    return new RevisionEngine::util::Random(seed ^ l);
}

bool Chunk::isEmpty()
{
    return false;
}

void Chunk::removeUnknownBlocks()
{
    ChunkBlockMap::removeUnknownBlockIDs(blocks, 256 * worldObj->worldHeight);
}

void Chunk::populateChunk(IChunkProvider* ichunkprovider, IChunkProvider* ichunkprovider1, int i, int j)
{
    if (!isTerrainPopulated && ichunkprovider->chunkExists(i + 1, j + 1) && ichunkprovider->chunkExists(i, j + 1) && ichunkprovider->chunkExists(i + 1, j))
    {
        ichunkprovider->populate(ichunkprovider1, i, j);
    }
    if (ichunkprovider->chunkExists(i - 1, j) && !ichunkprovider->provideChunk(i - 1, j)->isTerrainPopulated && ichunkprovider->chunkExists(i - 1, j + 1) && ichunkprovider->chunkExists(i, j + 1) && ichunkprovider->chunkExists(i - 1, j + 1))
    {
        ichunkprovider->populate(ichunkprovider1, i - 1, j);
    }
    if (ichunkprovider->chunkExists(i, j - 1) && !ichunkprovider->provideChunk(i, j - 1)->isTerrainPopulated && ichunkprovider->chunkExists(i + 1, j - 1) && ichunkprovider->chunkExists(i + 1, j - 1) && ichunkprovider->chunkExists(i + 1, j))
    {
        ichunkprovider->populate(ichunkprovider1, i, j - 1);
    }
    if (ichunkprovider->chunkExists(i - 1, j - 1) && !ichunkprovider->provideChunk(i - 1, j - 1)->isTerrainPopulated && ichunkprovider->chunkExists(i, j - 1) && ichunkprovider->chunkExists(i - 1, j))
    {
        ichunkprovider->populate(ichunkprovider1, i - 1, j - 1);
    }
}

int Chunk::getPrecipitationHeight(int i, int j)
{
    int k = i | j << 4;
    int l = precipitationHeightMap[k];
    if (l == -999)
    {
        int i1 = worldObj->worldHeight - 1;
        for (l = -1; i1 > 0 && l == -1;)
        {
            int j1 = getBlockID(i, i1, j);
            Material* material = j1 != 0 ? Block::blocksList[j1]->blockMaterial : Material::air;
            if (!material->getIsSolid() && !material->getIsLiquid())
            {
                i1--;
            }
            else
            {
                l = i1 + 1;
            }
        }
        precipitationHeightMap[k] = l;
    }
    return l;
}

void Chunk::updateSkylight()
{
    if (field_40741_v && !worldObj->worldProvider->hasNoSky)
    {
        updateSkylight_do();
    }
}

ChunkCoordIntPair Chunk::getChunkCoordIntPair()
{
    return ChunkCoordIntPair(xPosition, zPosition);
}

} // namespace RevisionEngine
