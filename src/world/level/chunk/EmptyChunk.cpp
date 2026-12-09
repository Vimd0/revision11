#include "world/level/chunk/EmptyChunk.h"
#include "world/entity/Entity.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/World.h"
#include "util/Random.h"

#include <cstdint>

namespace RevisionEngine
{

EmptyChunk::EmptyChunk(World* world, int i, int j) : Chunk(world, i, j)
{
    neverSave = true;
}

EmptyChunk::EmptyChunk(World* world, std::uint8_t* abyte0, int i, int j) : Chunk(world, abyte0, i, j)
{
    neverSave = true;
}

bool EmptyChunk::isAtLocation(int i, int j)
{
    return i == xPosition && j == zPosition;
}

int EmptyChunk::getHeightValue(int i, int j)
{
    (void)i;
    (void)j;
    return 0;
}

void EmptyChunk::func_1014_a()
{
}

void EmptyChunk::generateHeightMap()
{
}

void EmptyChunk::generateSkylightMap()
{
}

void EmptyChunk::func_4143_d()
{
}

int EmptyChunk::getBlockID(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    return 0;
}

bool EmptyChunk::setBlockIDWithMetadata(int i, int j, int k, int l, int i1)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    (void)i1;
    return true;
}

bool EmptyChunk::setBlockID(int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return true;
}

int EmptyChunk::getBlockMetadata(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    return 0;
}

bool EmptyChunk::setBlockMetadata(int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return false;
}

int EmptyChunk::getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k)
{
    (void)enumskyblock;
    (void)i;
    (void)j;
    (void)k;
    return 0;
}

void EmptyChunk::setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l)
{
    (void)enumskyblock;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
}

int EmptyChunk::getBlockLightValue(int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return 0;
}

void EmptyChunk::addEntity(Entity* entity)
{
    (void)entity;
}

void EmptyChunk::removeEntity(Entity* entity)
{
    (void)entity;
}

void EmptyChunk::removeEntityAtIndex(Entity* entity, int i)
{
    (void)entity;
    (void)i;
}

bool EmptyChunk::canBlockSeeTheSky(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    return false;
}

TileEntity* EmptyChunk::getChunkBlockTileEntity(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

void EmptyChunk::addTileEntity(TileEntity* tileentity)
{
    (void)tileentity;
}

void EmptyChunk::setChunkBlockTileEntity(int i, int j, int k, TileEntity* tileentity)
{
    (void)i;
    (void)j;
    (void)k;
    (void)tileentity;
}

void EmptyChunk::removeChunkBlockTileEntity(int i, int j, int k)
{
    (void)i;
    (void)j;
    (void)k;
}

void EmptyChunk::onChunkLoad()
{
}

void EmptyChunk::onChunkUnload()
{
}

void EmptyChunk::setChunkModified()
{
}

void EmptyChunk::getEntitiesWithinAABBForEntity(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<Entity*>& list)
{
    (void)entity;
    (void)axisalignedbb;
    (void)list;
}

bool EmptyChunk::needsSaving(bool flag)
{
    (void)flag;
    return false;
}

int EmptyChunk::setChunkData(std::uint8_t* abyte0, int i, int j, int k, int l, int i1, int j1, int k1)
{
    (void)abyte0;
    (void)k1;
    int l1 = l - i;
    int i2 = i1 - j;
    int j2 = j1 - k;
    int k2 = l1 * i2 * j2;
    return k2 + (k2 / 2) * 3;
}

RevisionEngine::util::Random* EmptyChunk::getRandomWithSeed(long l)
{
    const std::uint32_t xx = static_cast<std::uint32_t>(xPosition);
    const std::uint32_t zz = static_cast<std::uint32_t>(zPosition);
    std::int64_t seed = worldObj->getWorldSeed() + static_cast<std::int64_t>(static_cast<std::int32_t>(xx * xx * 0x4c1906u)) + static_cast<std::int64_t>(static_cast<std::int32_t>(xx * 0x5ac0dbu)) + static_cast<std::int64_t>(static_cast<std::int32_t>(zz * zz)) * 0x4307a7LL + static_cast<std::int64_t>(static_cast<std::int32_t>(zz * 0x5f24fu));
    return new RevisionEngine::util::Random(seed ^ l);
}

bool EmptyChunk::isEmpty()
{
    return true;
}

} // namespace RevisionEngine
