#include "world/level/chunk/ChunkCache.h"

#include "world/level/block/Block.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

namespace RevisionEngine
{

namespace
{

constexpr int WORLD_COORD_MIN = static_cast<int>(0xfe363c80);
constexpr int WORLD_COORD_MAX = 0x1c9c380;

} // namespace

ChunkCache::ChunkCache(World* world, int i, int j, int k, int l, int i1, int j1)
    : worldObj(world)
{
    (void)j;
    (void)i1;
    chunkX = i >> 4;
    chunkZ = k >> 4;
    int k1 = l >> 4;
    int l1 = j1 >> 4;
    chunkArrayWidth = (k1 - chunkX) + 1;
    chunkArrayDepth = (l1 - chunkZ) + 1;
    chunkArray = new Chunk*[chunkArrayWidth * chunkArrayDepth]();
    for (int i2 = chunkX; i2 <= k1; i2++)
    {
        for (int j2 = chunkZ; j2 <= l1; j2++)
        {
            chunkArray[(i2 - chunkX) * chunkArrayDepth + (j2 - chunkZ)] = world->getChunkFromChunkCoords(i2, j2);
        }
    }
}

ChunkCache::~ChunkCache()
{
    delete[] chunkArray;
}

int ChunkCache::getBlockId(int i, int j, int k)
{
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldObj->worldHeight)
    {
        return 0;
    }
    int l = (i >> 4) - chunkX;
    int i1 = (k >> 4) - chunkZ;
    if (l < 0 || l >= chunkArrayWidth || i1 < 0 || i1 >= chunkArrayDepth)
    {
        return 0;
    }
    Chunk* chunk = chunkArray[l * chunkArrayDepth + i1];
    if (chunk == nullptr)
    {
        return 0;
    }
    else
    {
        return chunk->getBlockID(i & 0xf, j, k & 0xf);
    }
}

TileEntity* ChunkCache::getBlockTileEntity(int i, int j, int k)
{
    int l = (i >> 4) - chunkX;
    int i1 = (k >> 4) - chunkZ;
    return chunkArray[l * chunkArrayDepth + i1]->getChunkBlockTileEntity(i & 0xf, j, k & 0xf);
}

float ChunkCache::getBrightness(int i, int j, int k, int l)
{
    int i1 = getLightValue(i, j, k);
    if (i1 < l)
    {
        i1 = l;
    }
    return worldObj->worldProvider->lightBrightnessTable[i1];
}

int ChunkCache::getLightBrightnessForSkyBlocks(int i, int j, int k, int l)
{
    int i1 = getSkyBlockTypeBrightness(EnumSkyBlock::Sky, i, j, k);
    int j1 = getSkyBlockTypeBrightness(EnumSkyBlock::Block, i, j, k);
    if (j1 < l)
    {
        j1 = l;
    }
    return i1 << 20 | j1 << 4;
}

float ChunkCache::getLightBrightness(int i, int j, int k)
{
    return worldObj->worldProvider->lightBrightnessTable[getLightValue(i, j, k)];
}

int ChunkCache::getLightValue(int i, int j, int k)
{
    return getLightValueExt(i, j, k, true);
}

int ChunkCache::getLightValueExt(int i, int j, int k, bool flag)
{
    if (i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k > WORLD_COORD_MAX)
    {
        return 15;
    }
    if (flag)
    {
        int l = getBlockId(i, j, k);
        if (l == Block::stairSingle->blockID || l == Block::tilledField->blockID || l == Block::stairCompactPlanks->blockID || l == Block::stairCompactCobblestone->blockID)
        {
            int k1 = getLightValueExt(i, j + 1, k, false);
            int i2 = getLightValueExt(i + 1, j, k, false);
            int j2 = getLightValueExt(i - 1, j, k, false);
            int k2 = getLightValueExt(i, j, k + 1, false);
            int l2 = getLightValueExt(i, j, k - 1, false);
            if (i2 > k1)
            {
                k1 = i2;
            }
            if (j2 > k1)
            {
                k1 = j2;
            }
            if (k2 > k1)
            {
                k1 = k2;
            }
            if (l2 > k1)
            {
                k1 = l2;
            }
            return k1;
        }
    }
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldObj->worldHeight)
    {
        int i1 = 15 - worldObj->skylightSubtracted;
        if (i1 < 0)
        {
            i1 = 0;
        }
        return i1;
    }
    else
    {
        int j1 = (i >> 4) - chunkX;
        int l1 = (k >> 4) - chunkZ;
        return chunkArray[j1 * chunkArrayDepth + l1]->getBlockLightValue(i & 0xf, j, k & 0xf, worldObj->skylightSubtracted);
    }
}

int ChunkCache::getBlockMetadata(int i, int j, int k)
{
    if (j < 0)
    {
        return 0;
    }
    if (j >= worldObj->worldHeight)
    {
        return 0;
    }
    else
    {
        int l = (i >> 4) - chunkX;
        int i1 = (k >> 4) - chunkZ;
        return chunkArray[l * chunkArrayDepth + i1]->getBlockMetadata(i & 0xf, j, k & 0xf);
    }
}

Material* ChunkCache::getBlockMaterial(int i, int j, int k)
{
    int l = getBlockId(i, j, k);
    if (l == 0)
    {
        return Material::air;
    }
    else
    {
        return Block::blocksList[l]->blockMaterial;
    }
}

WorldChunkManager* ChunkCache::getWorldChunkManager()
{
    return worldObj->getWorldChunkManager();
}

bool ChunkCache::isBlockOpaqueCube(int i, int j, int k)
{
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block == nullptr)
    {
        return false;
    }
    else
    {
        return block->isOpaqueCube();
    }
}

bool ChunkCache::isBlockNormalCube(int i, int j, int k)
{
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    if (block == nullptr)
    {
        return false;
    }
    else
    {
        return block->blockMaterial->getIsSolid() && block->renderAsNormalBlock();
    }
}

bool ChunkCache::isAirBlock(int i, int j, int k)
{
    Block* block = Block::blocksList[getBlockId(i, j, k)];
    return block == nullptr;
}

int ChunkCache::getSkyBlockTypeBrightness(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    if (j < 0)
    {
        j = 0;
    }
    if (j >= worldObj->worldHeight)
    {
        j = worldObj->worldHeight - 1;
    }
    if (j < 0 || j >= worldObj->worldHeight || i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k > WORLD_COORD_MAX)
    {
        return enumSkyBlockDefaultLightValue(enumskyblock);
    }
    if (Block::useNeighborBrightness[getBlockId(i, j, k)])
    {
        int l = getSpecialBlockBrightness(enumskyblock, i, j + 1, k);
        int j1 = getSpecialBlockBrightness(enumskyblock, i + 1, j, k);
        int l1 = getSpecialBlockBrightness(enumskyblock, i - 1, j, k);
        int i2 = getSpecialBlockBrightness(enumskyblock, i, j, k + 1);
        int j2 = getSpecialBlockBrightness(enumskyblock, i, j, k - 1);
        if (j1 > l)
        {
            l = j1;
        }
        if (l1 > l)
        {
            l = l1;
        }
        if (i2 > l)
        {
            l = i2;
        }
        if (j2 > l)
        {
            l = j2;
        }
        return l;
    }
    else
    {
        int i1 = (i >> 4) - chunkX;
        int k1 = (k >> 4) - chunkZ;
        return chunkArray[i1 * chunkArrayDepth + k1]->getSavedLightValue(enumskyblock, i & 0xf, j, k & 0xf);
    }
}

int ChunkCache::getSpecialBlockBrightness(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    if (j < 0)
    {
        j = 0;
    }
    if (j >= worldObj->worldHeight)
    {
        j = worldObj->worldHeight - 1;
    }
    if (j < 0 || j >= worldObj->worldHeight || i < WORLD_COORD_MIN || k < WORLD_COORD_MIN || i >= WORLD_COORD_MAX || k > WORLD_COORD_MAX)
    {
        return enumSkyBlockDefaultLightValue(enumskyblock);
    }
    else
    {
        int l = (i >> 4) - chunkX;
        int i1 = (k >> 4) - chunkZ;
        return chunkArray[l * chunkArrayDepth + i1]->getSavedLightValue(enumskyblock, i & 0xf, j, k & 0xf);
    }
}

int ChunkCache::getWorldHeight()
{
    return worldObj->worldHeight;
}

} // namespace RevisionEngine
