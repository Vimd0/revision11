#include "world/level/levelgen/MapGenBase.h"

#include <cstdint>

#include "world/level/IChunkProvider.h"
#include "world/level/World.h"

namespace RevisionEngine
{

MapGenBase::MapGenBase() : range(8), rand(), worldObj(nullptr)
{
}

MapGenBase::~MapGenBase()
{
}

void MapGenBase::generate(IChunkProvider* ichunkprovider, World* world, int i, int j, std::uint8_t* abyte0)
{
    (void)ichunkprovider;
    int k = range;
    worldObj = world;
    rand.setSeed(world->getWorldSeed());
    std::int64_t l = rand.nextLong();
    std::int64_t l1 = rand.nextLong();
    for (int i1 = i - k; i1 <= i + k; i1++)
    {
        for (int j1 = j - k; j1 <= j + k; j1++)
        {
            std::int64_t l2 = static_cast<std::int64_t>(i1) * l;
            std::int64_t l3 = static_cast<std::int64_t>(j1) * l1;
            rand.setSeed(l2 ^ l3 ^ world->getWorldSeed());
            recursiveGenerate(world, i1, j1, i, j, abyte0);
        }
    }
}

void MapGenBase::recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    (void)abyte0;
}

} // namespace RevisionEngine
