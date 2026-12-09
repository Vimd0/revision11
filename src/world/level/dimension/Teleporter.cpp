#include "world/level/dimension/Teleporter.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockPortal.h"
#include "world/entity/Entity.h"
#include "world/level/material/Material.h"
#include "world/level/EnumWorldType.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/level/WorldInfo.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

namespace
{

void placeEndPlatform(World* world, int x, int y, int z)
{
    for (int dx = -2; dx <= 2; dx++)
    {
        for (int dz = -2; dz <= 2; dz++)
        {
            for (int dy = -1; dy < 3; dy++)
            {
                const bool floor = dy < 0;
                world->setBlockWithNotify(x + dx, y + dy, z + dz, floor ? Block::obsidian->blockID : 0);
            }
        }
    }
}

} // namespace

Teleporter::Teleporter()
{
    random = new util::Random();
}

void Teleporter::placeInPortal(World* world, Entity* entity)
{
    if (world->worldProvider->worldType == 1)
    {
        // Beta End terrain is a natural sky island. Build the standard End
        // obsidian pad into its surface, and snap there because the world-entry
        // position is applied before the destination world has loaded chunks.
        if (world->getWorldInfo()->func_46133_t() == EnumWorldType::BETA)
        {
            const int x = util::MathHelper::floor_double(entity->posX);
            const int z = util::MathHelper::floor_double(entity->posZ);
            const int surface = world->getTopSolidOrLiquidBlock(x, z);
            const int standingY = surface > 0 ? surface : 96;
            placeEndPlatform(world, x, standingY, z);
            entity->setLocationAndAngles(entity->posX, static_cast<double>(standingY), entity->posZ, entity->rotationYaw, 0.0f);
            entity->motionX = entity->motionY = entity->motionZ = 0.0;
            return;
        }
        int i = util::MathHelper::floor_double(entity->posX);
        int j = util::MathHelper::floor_double(entity->posY) - 1;
        int k = util::MathHelper::floor_double(entity->posZ);
        placeEndPlatform(world, i, j, k);
        entity->setLocationAndAngles(i, j, k, entity->rotationYaw, 0.0f);
        entity->motionX = entity->motionY = entity->motionZ = 0.0;
        return;
    }
    if (!placeInExistingPortal(world, entity))
    {
        createPortal(world, entity);
        placeInExistingPortal(world, entity);
    }
}

bool Teleporter::placeInExistingPortal(World* world, Entity* entity)
{
    int c = 128;
    double d = -1.0;
    int i = 0;
    int j = 0;
    int k = 0;
    int l = util::MathHelper::floor_double(entity->posX);
    int i1 = util::MathHelper::floor_double(entity->posZ);
    for (int j1 = l - c; j1 <= l + c; j1++)
    {
        double d1 = (static_cast<double>(j1) + 0.5) - entity->posX;
        for (int j2 = i1 - c; j2 <= i1 + c; j2++)
        {
            double d3 = (static_cast<double>(j2) + 0.5) - entity->posZ;
            for (int k2 = world->worldHeight - 1; k2 >= 0; k2--)
            {
                if (world->getBlockId(j1, k2, j2) != Block::portal->blockID)
                {
                    continue;
                }
                for (; world->getBlockId(j1, k2 - 1, j2) == Block::portal->blockID; k2--)
                {
                }
                double d5 = (static_cast<double>(k2) + 0.5) - entity->posY;
                double d7 = d1 * d1 + d5 * d5 + d3 * d3;
                if (d < 0.0 || d7 < d)
                {
                    d = d7;
                    i = j1;
                    j = k2;
                    k = j2;
                }
            }
        }
    }
    if (d >= 0.0)
    {
        int k1 = i;
        int l1 = j;
        int i2 = k;
        double d2 = static_cast<double>(k1) + 0.5;
        double d4 = static_cast<double>(l1) + 0.5;
        double d6 = static_cast<double>(i2) + 0.5;
        if (world->getBlockId(k1 - 1, l1, i2) == Block::portal->blockID)
        {
            d2 -= 0.5;
        }
        if (world->getBlockId(k1 + 1, l1, i2) == Block::portal->blockID)
        {
            d2 += 0.5;
        }
        if (world->getBlockId(k1, l1, i2 - 1) == Block::portal->blockID)
        {
            d6 -= 0.5;
        }
        if (world->getBlockId(k1, l1, i2 + 1) == Block::portal->blockID)
        {
            d6 += 0.5;
        }
        entity->setLocationAndAngles(d2, d4, d6, entity->rotationYaw, 0.0f);
        entity->motionX = entity->motionY = entity->motionZ = 0.0;
        return true;
    }
    return false;
}

bool Teleporter::createPortal(World* world, Entity* entity)
{
    int byte0 = 16;
    double d = -1.0;
    int i = util::MathHelper::floor_double(entity->posX);
    int j = util::MathHelper::floor_double(entity->posY);
    int k = util::MathHelper::floor_double(entity->posZ);
    int l = i;
    int i1 = j;
    int j1 = k;
    int k1 = 0;
    int l1 = random->nextInt(4);
    for (int i2 = i - byte0; i2 <= i + byte0; i2++)
    {
        double d1 = (static_cast<double>(i2) + 0.5) - entity->posX;
        for (int j3 = k - byte0; j3 <= k + byte0; j3++)
        {
            double d3 = (static_cast<double>(j3) + 0.5) - entity->posZ;
            for (int k4 = world->worldHeight - 1; k4 >= 0; k4--)
            {
                if (!world->isAirBlock(i2, k4, j3))
                {
                    continue;
                }
                for (; k4 > 0 && world->isAirBlock(i2, k4 - 1, j3); k4--)
                {
                }
                bool done = false;
                for (int k5 = l1; k5 < l1 + 4 && !done; k5++)
                {
                    int l6 = k5 % 2;
                    int i8 = 1 - l6;
                    if (k5 % 4 >= 2)
                    {
                        l6 = -l6;
                        i8 = -i8;
                    }
                    for (int j9 = 0; j9 < 3; j9++)
                    {
                        for (int k10 = 0; k10 < 4; k10++)
                        {
                            for (int l11 = -1; l11 < 4; l11++)
                            {
                                int j12 = i2 + (k10 - 1) * l6 + j9 * i8;
                                int l12 = k4 + l11;
                                int j13 = (j3 + (k10 - 1) * i8) - j9 * l6;
                                if ((l11 < 0 && !world->getBlockMaterial(j12, l12, j13)->isSolid()) || (l11 >= 0 && !world->isAirBlock(j12, l12, j13)))
                                {
                                    done = true;
                                    break;
                                }
                            }
                            if (done)
                            {
                                break;
                            }
                        }
                        if (done)
                        {
                            break;
                        }
                    }
                    if (done)
                    {
                        continue;
                    }
                    double d5 = (static_cast<double>(k4) + 0.5) - entity->posY;
                    double d7 = d1 * d1 + d5 * d5 + d3 * d3;
                    if (d < 0.0 || d7 < d)
                    {
                        d = d7;
                        l = i2;
                        i1 = k4;
                        j1 = j3;
                        k1 = k5 % 4;
                    }
                }
            }
        }
    }
    if (d < 0.0)
    {
        for (int j2 = i - byte0; j2 <= i + byte0; j2++)
        {
            double d2 = (static_cast<double>(j2) + 0.5) - entity->posX;
            for (int k3 = k - byte0; k3 <= k + byte0; k3++)
            {
                double d4 = (static_cast<double>(k3) + 0.5) - entity->posZ;
                for (int l4 = world->worldHeight - 1; l4 >= 0; l4--)
                {
                    if (!world->isAirBlock(j2, l4, k3))
                    {
                        continue;
                    }
                    for (; l4 > 0 && world->isAirBlock(j2, l4 - 1, k3); l4--)
                    {
                    }
                    bool done = false;
                    for (int l5 = l1; l5 < l1 + 2 && !done; l5++)
                    {
                        int i7 = l5 % 2;
                        int j8 = 1 - i7;
                        for (int k9 = 0; k9 < 4; k9++)
                        {
                            for (int l10 = -1; l10 < 4; l10++)
                            {
                                int i12 = j2 + (k9 - 1) * i7;
                                int k12 = l4 + l10;
                                int i13 = k3 + (k9 - 1) * j8;
                                if ((l10 < 0 && !world->getBlockMaterial(i12, k12, i13)->isSolid()) ||
                                    (l10 >= 0 && !world->isAirBlock(i12, k12, i13)))
                                {
                                    done = true;
                                    break;
                                }
                            }
                            if (done)
                            {
                                break;
                            }
                        }
                        if (done)
                        {
                            continue;
                        }
                        double d6 = (static_cast<double>(l4) + 0.5) - entity->posY;
                        double d8 = d2 * d2 + d6 * d6 + d4 * d4;
                        if (d < 0.0 || d8 < d)
                        {
                            d = d8;
                            l = j2;
                            i1 = l4;
                            j1 = k3;
                            k1 = l5 % 2;
                        }
                    }
                }
            }
        }
    }
    int k2 = k1;
    int l2 = l;
    int i3 = i1;
    int l3 = j1;
    int i4 = k2 % 2;
    int j4 = 1 - i4;
    if (k2 % 4 >= 2)
    {
        i4 = -i4;
        j4 = -j4;
    }
    if (d < 0.0)
    {
        if (i1 < 70)
        {
            i1 = 70;
        }
        if (i1 > world->worldHeight - 10)
        {
            i1 = world->worldHeight - 10;
        }
        i3 = i1;
        for (int i5 = -1; i5 <= 1; i5++)
        {
            for (int i6 = 1; i6 < 3; i6++)
            {
                for (int j7 = -1; j7 < 3; j7++)
                {
                    int k8 = l2 + (i6 - 1) * i4 + i5 * j4;
                    int l9 = i3 + j7;
                    int i11 = (l3 + (i6 - 1) * j4) - i5 * i4;
                    bool flag = j7 < 0;
                    world->setBlockWithNotify(k8, l9, i11, flag ? Block::obsidian->blockID : 0);
                }
            }
        }
    }
    for (int j5 = 0; j5 < 4; j5++)
    {
        world->editingBlocks = true;
        for (int j6 = 0; j6 < 4; j6++)
        {
            for (int k7 = -1; k7 < 4; k7++)
            {
                int l8 = l2 + (j6 - 1) * i4;
                int i10 = i3 + k7;
                int j11 = l3 + (j6 - 1) * j4;
                bool flag1 = j6 == 0 || j6 == 3 || k7 == -1 || k7 == 3;
                world->setBlockWithNotify(l8, i10, j11, flag1 ? Block::obsidian->blockID : Block::portal->blockID);
            }
        }
        world->editingBlocks = false;
        for (int k6 = 0; k6 < 4; k6++)
        {
            for (int l7 = -1; l7 < 4; l7++)
            {
                int i9 = l2 + (k6 - 1) * i4;
                int j10 = i3 + l7;
                int k11 = l3 + (k6 - 1) * j4;
                world->notifyBlocksOfNeighborChange(i9, j10, k11, world->getBlockId(i9, j10, k11));
            }
        }
    }
    return true;
}

} // namespace RevisionEngine