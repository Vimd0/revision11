#include "world/level/levelgen/feature/WorldGenSpikes.h"

#include "world/level/block/Block.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenSpikes::WorldGenSpikes(int i)
{
    field_40197_a = i;
}

bool WorldGenSpikes::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    if (!world->isAirBlock(i, j, k) || world->getBlockId(i, j - 1, k) != field_40197_a)
    {
        return false;
    }
    int l = random.nextInt(32) + 6;
    int i1 = random.nextInt(4) + 1;
    for (int j1 = i - i1; j1 <= i + i1; j1++)
    {
        for (int l1 = k - i1; l1 <= k + i1; l1++)
        {
            int j2 = j1 - i;
            int l2 = l1 - k;
            if (j2 * j2 + l2 * l2 <= i1 * i1 + 1 && world->getBlockId(j1, j - 1, l1) != field_40197_a)
            {
                return false;
            }
        }
    }

    for (int k1 = j; k1 < j + l && k1 < world->worldHeight; k1++)
    {
        for (int i2 = i - i1; i2 <= i + i1; i2++)
        {
            for (int k2 = k - i1; k2 <= k + i1; k2++)
            {
                int i3 = i2 - i;
                int j3 = k2 - k;
                if (i3 * i3 + j3 * j3 <= i1 * i1 + 1)
                {
                    world->setBlockWithNotify(i2, k1, k2, Block::obsidian->blockID);
                }
            }
        }
    }

    EntityEnderCrystal* entityendercrystal = new EntityEnderCrystal(world);
    entityendercrystal->setLocationAndAngles((double)i + 0.5, (double)(j + l), (double)k + 0.5, random.nextFloat() * 360.0f, 0.0f);
    world->spawnEntityInWorld(entityendercrystal);
    world->setBlockWithNotify(i, j + l, k, Block::bedrock->blockID);
    return true;
}


bool WorldGenSpikes::generateWithIndex(World* world, RevisionEngine::util::Random& random, int i, int j, int k, int index, int radius)
{
    return generateWithIndexYaw(world, random.nextFloat() * 360.0f, i, j, k, index, radius);
}

bool WorldGenSpikes::generateWithIndexYaw(World* world, float yaw, int i, int j, int k, int index, int radius)
{
    int height = 12 + index * 3;
    if (radius < 1)
    {
        radius = 1;
    }

    int surface = world->getTopSolidOrLiquidBlock(i, k);
    if (surface <= 0 || surface >= world->worldHeight - 1)
    {
        return false;
    }
    for (int xx = i - radius; xx <= i + radius; ++xx)
    {
        for (int zz = k - radius; zz <= k + radius; ++zz)
        {
            int xd = xx - i;
            int zd = zz - k;
            if (xd * xd + zd * zd > radius * radius + 1)
            {
                continue;
            }
            const int columnSurface = world->getTopSolidOrLiquidBlock(xx, zz);
            if (columnSurface <= 0)
            {
                // Void under the footprint: there is no island to build on.
                return false;
            }
            if (columnSurface < surface)
            {
                surface = columnSurface;
            }
        }
    }
    j = surface;

    for (int yy = j; yy < j + height && yy < world->worldHeight; ++yy)
    {
        for (int xx = i - radius; xx <= i + radius; ++xx)
        {
            for (int zz = k - radius; zz <= k + radius; ++zz)
            {
                int xd = xx - i;
                int zd = zz - k;
                if (xd * xd + zd * zd <= radius * radius + 1)
                {
                    world->setBlockWithNotify(xx, yy, zz, Block::obsidian->blockID);
                }
            }
        }
    }

    if (index > 5)
    {
        for (int yy = j + height; yy <= j + height + 2; ++yy)
        {
            for (int xx = i - 2; xx <= i + 2; ++xx)
            {
                for (int zz = k - 2; zz <= k + 2; ++zz)
                {
                    int xd = xx - i;
                    int zd = zz - k;
                    if (xd * xd + zd * zd >= 4)
                    {
                        world->setBlockWithNotify(xx, yy, zz, Block::fenceIron->blockID);
                    }
                }
            }
        }
        int capY = j + height + 3;
        for (int xx = i - 2; xx <= i + 2; ++xx)
        {
            for (int zz = k - 2; zz <= k + 2; ++zz)
            {
                world->setBlockWithNotify(xx, capY, zz, Block::fenceIron->blockID);
            }
        }
    }

    EntityEnderCrystal* crystal = new EntityEnderCrystal(world);
    crystal->setLocationAndAngles((double)i + 0.5, (double)(j + height), (double)k + 0.5, yaw, 0.0f);
    world->spawnEntityInWorld(crystal);
    world->setBlockWithNotify(i, j + height, k, Block::bedrock->blockID);
    return true;
}

} // namespace RevisionEngine
