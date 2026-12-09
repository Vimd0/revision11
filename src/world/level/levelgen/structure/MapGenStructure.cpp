#include "world/level/levelgen/structure/MapGenStructure.h"

#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/IChunkProvider.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureStart.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

MapGenStructure::MapGenStructure() : MapGenBase(), coordMap()
{
}

MapGenStructure::~MapGenStructure()
{
}

void MapGenStructure::generate(IChunkProvider* ichunkprovider, World* world, int i, int j, std::uint8_t* abyte0)
{
    MapGenBase::generate(ichunkprovider, world, i, j, abyte0);
}

void MapGenStructure::recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0)
{
    (void)world;
    (void)k;
    (void)l;
    (void)abyte0;
    if (coordMap.find(ChunkCoordIntPair::chunkXZ2Int(i, j)) != coordMap.end())
    {
        return;
    }
    int i1 = rand.nextInt();
    (void)i1;
    if (canSpawnStructureAtCoords(i, j))
    {
        StructureStart* structurestart = getStructureStart(i, j);
        coordMap[ChunkCoordIntPair::chunkXZ2Int(i, j)] = structurestart;
    }
}

bool MapGenStructure::generateStructuresInChunk(World* world, RevisionEngine::util::Random& random, int i, int j)
{
    int k = (i << 4) + 8;
    int l = (j << 4) + 8;
    bool flag = false;
    for (const auto& coordMapEntry : coordMap)
    {
        StructureStart* structurestart = coordMapEntry.second;
        if (structurestart->isSizeableStructure() && structurestart->getBoundingBox().isInsideStructureBB(k, l, k + 15, l + 15))
        {
            structurestart->generateStructure(world, random, StructureBoundingBox(k, l, k + 15, l + 15));
            flag = true;
        }
    }
    return flag;
}

bool MapGenStructure::func_40483_a(int i, int j, int k)
{
    for (const auto& coordMapEntry : coordMap)
    {
        StructureStart* structurestart = coordMapEntry.second;
        if (!structurestart->isSizeableStructure() || !structurestart->getBoundingBox().isInsideStructureBB(i, k, i, k))
        {
            continue;
        }
        for (auto& structurecomponent : structurestart->func_40560_b())
        {
            if (structurecomponent->getBoundingBox().isVecInside(i, j, k))
            {
                return true;
            }
        }
    }
    return false;
}

ChunkPosition* MapGenStructure::func_40484_a(World* world, int i, int j, int k)
{
    worldObj = world;
    rand.setSeed(world->getWorldSeed());
    std::int64_t l = rand.nextLong();
    std::int64_t l1 = rand.nextLong();
    std::int64_t l2 = static_cast<std::int64_t>(i >> 4) * l;
    std::int64_t l3 = static_cast<std::int64_t>(k >> 4) * l1;
    rand.setSeed(l2 ^ l3 ^ world->getWorldSeed());
    recursiveGenerate(world, i >> 4, k >> 4, 0, 0, nullptr);
    double d = 1.7976931348623157E+308;
    ChunkPosition* chunkposition = nullptr;
    for (const auto& coordMapEntry : coordMap)
    {
        StructureStart* structurestart = coordMapEntry.second;
        if (structurestart->isSizeableStructure())
        {
            StructureComponent* structurecomponent = structurestart->func_40560_b()[0];
            ChunkPosition chunkposition2 = structurecomponent->func_40008_a_();
            int i1 = chunkposition2.x - i;
            int k1 = chunkposition2.y - j;
            int j2 = chunkposition2.z - k;
            double d1 = i1 + i1 * k1 * k1 + j2 * j2;
            if (d1 < d)
            {
                d = d1;
                chunkposition = new ChunkPosition(chunkposition2);
            }
        }
    }
    if (chunkposition != nullptr)
    {
        return chunkposition;
    }
    std::vector<ChunkPosition*>* obj = func_40482_a();
    if (obj != nullptr)
    {
        ChunkPosition* chunkposition1 = nullptr;
        for (auto& chunkposition3 : *obj)
        {
            int j1 = chunkposition3->x - i;
            int i2 = chunkposition3->y - j;
            int k2 = chunkposition3->z - k;
            double d2 = j1 + j1 * i2 * i2 + k2 * k2;
            if (d2 < d)
            {
                d = d2;
                chunkposition1 = chunkposition3;
            }
        }
        return chunkposition1;
    }
    else
    {
        return nullptr;
    }
}

std::vector<ChunkPosition*>* MapGenStructure::func_40482_a()
{
    return nullptr;
}

} // namespace RevisionEngine
