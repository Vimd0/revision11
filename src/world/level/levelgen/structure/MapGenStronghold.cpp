#include "world/level/levelgen/structure/MapGenStronghold.h"

#include <cmath>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <vector>

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureStrongholdStart.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/Random.h"

namespace RevisionEngine
{

MapGenStronghold::MapGenStronghold() : MapGenStructure(), allowedBiomeGenBases({ BiomeGenBase::desert, BiomeGenBase::forest, BiomeGenBase::extremeHills, BiomeGenBase::swampland, BiomeGenBase::taiga, BiomeGenBase::icePlains, BiomeGenBase::iceMountains, BiomeGenBase::field_46049_s, BiomeGenBase::field_46048_t, BiomeGenBase::field_46046_v }), ranBiomeCheck(false), structureCoords(3, nullptr)
{
}

bool MapGenStronghold::canSpawnStructureAtCoords(int i, int j)
{
    if (!ranBiomeCheck)
    {
        // Console placement: a 54-chunk map cannot hold the Java 32-chunk ring,
        // so the strongholds are pulled in to 3-6 chunks from spawn.
        const int worldLimitBlocks = worldObj->getWorldSizeBlocks();
        const int worldLimitChunks = worldLimitBlocks > 0 ? worldLimitBlocks / 16 : 0;
        const bool smallWorld = worldLimitChunks > 0 && worldLimitChunks < 72;

        RevisionEngine::util::Random random;
        random.setSeed(worldObj->getWorldSeed());
        double d = random.nextDouble() * 3.1415926535897931 * 2.0;
        for (int i1 = 0; i1 < 3; i1++)
        {
            double d1 = smallWorld ? (1.25 + random.nextDouble()) * (3 + random.nextInt(4)) : (1.25 + random.nextDouble()) * 32.0;
            int j1 = static_cast<int>(std::round(std::cos(d) * d1));
            int k1 = static_cast<int>(std::round(std::sin(d) * d1));
            std::vector<BiomeGenBase*> arraylist(allowedBiomeGenBases);
            ChunkPosition* chunkposition = worldObj->getWorldChunkManager()->func_35556_a((j1 << 4) + 8, (k1 << 4) + 8, 112, arraylist, random);
            if (chunkposition != nullptr)
            {
                j1 = chunkposition->x >> 4;
                k1 = chunkposition->z >> 4;
            }
            else
            {
                std::printf("Placed stronghold in INVALID biome at (%d, %d)\n", j1, k1);
            }
            if (worldLimitChunks > 0)
            {
                // Keep the whole stronghold (about 7 chunks of reach) inside
                // the finite map instead of cutting rooms off at the border.
                // Pocket worlds start at chunk 0, console worlds at -half.
                const int margin = 7;
                const int minChunk = worldObj->getWorldMinChunk() + margin;
                const int maxChunk = worldObj->getWorldMaxChunk() - 1 - margin;
                if (j1 < minChunk) j1 = minChunk;
                if (j1 > maxChunk) j1 = maxChunk;
                if (k1 < minChunk) k1 = minChunk;
                if (k1 > maxChunk) k1 = maxChunk;
            }
            structureCoords[i1] = new ChunkCoordIntPair(j1, k1);
            d += 6.2831853071795862 / static_cast<double>(structureCoords.size());
        }

        ranBiomeCheck = true;
    }
    for (auto* chunkcoordintpair : structureCoords)
    {
        if (i == chunkcoordintpair->chunkXPos && j == chunkcoordintpair->chunkZPos)
        {
            REV11_LOG_DEBUG("%d, %d\n", i, j);
            return true;
        }
    }

    return false;
}

std::vector<ChunkPosition*>* MapGenStronghold::func_40482_a()
{
    std::vector<ChunkPosition*>* arraylist = new std::vector<ChunkPosition*>();
    for (auto* chunkcoordintpair : structureCoords)
    {
        if (chunkcoordintpair != nullptr)
        {
            arraylist->push_back(new ChunkPosition(chunkcoordintpair->func_40737_a(64)));
        }
    }

    return arraylist;
}

StructureStart* MapGenStronghold::getStructureStart(int i, int j)
{
    StructureStrongholdStart* structurestrongholdstart = nullptr;
    // Each attempt builds a whole structure, so an impossible placement used to
    // spin forever and allocate a new (leaked) start on every iteration.
    // The retry is bounded; if the map is too small or the layout cannot be built
    // at all, the chunk simply gets no stronghold instead of freezing the game.
    const int maxAttempts = 32;
    for (int attempt = 0; attempt < maxAttempts; attempt++)
    {
        StructureStrongholdStart* candidate = new StructureStrongholdStart(worldObj, rand, i, j);
        if (!candidate->func_40560_b().empty() &&
            static_cast<ComponentStrongholdStairs2*>(candidate->func_40560_b()[0])->field_40009_b != nullptr)
        {
            structurestrongholdstart = candidate;
            break;
        }
        delete candidate;
    }
    if (structurestrongholdstart == nullptr)
    {
        structurestrongholdstart = new StructureStrongholdStart(worldObj, rand, i, j);
    }
    return structurestrongholdstart;
}

} // namespace RevisionEngine
