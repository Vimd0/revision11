#include "world/MapGenStronghold.h"

#include <cmath>
#include <cstdio>
#include <vector>

#include "world/BiomeGenBase.h"
#include "world/ChunkCoordIntPair.h"
#include "world/ChunkPosition.h"
#include "world/ComponentStrongholdStairs2.h"
#include "world/StructureComponent.h"
#include "world/StructureStrongholdStart.h"
#include "world/World.h"
#include "world/WorldChunkManager.h"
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
        RevisionEngine::util::Random random;
        random.setSeed(worldObj->getWorldSeed());
        double d = random.nextDouble() * 3.1415926535897931 * 2.0;
        for (int i1 = 0; i1 < 3; i1++)
        {
            double d1 = (1.25 + random.nextDouble()) * 32.0;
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
            structureCoords[i1] = new ChunkCoordIntPair(j1, k1);
            d += 6.2831853071795862 / static_cast<double>(structureCoords.size());
        }

        ranBiomeCheck = true;
    }
    for (auto* chunkcoordintpair : structureCoords)
    {
        if (i == chunkcoordintpair->chunkXPos && j == chunkcoordintpair->chunkZPos)
        {
            std::printf("%d, %d\n", i, j);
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
    StructureStrongholdStart* structurestrongholdstart;
    do
    {
        structurestrongholdstart = new StructureStrongholdStart(worldObj, rand, i, j);
    } while (structurestrongholdstart->func_40560_b().empty() || static_cast<ComponentStrongholdStairs2*>(structurestrongholdstart->func_40560_b()[0])->field_40009_b == nullptr);
    return structurestrongholdstart;
}

} // namespace RevisionEngine
