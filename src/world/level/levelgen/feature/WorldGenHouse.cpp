#include "world/level/levelgen/feature/WorldGenHouse.h"

#include "world/level/block/Block.h"
#include "world/level/material/Material.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/item/ItemDoor.h"
#include "util/Random.h"
#include "world/level/IChunkProvider.h"
#include "world/level/World.h"

#include <cstddef>
#include <vector>

namespace RevisionEngine
{

namespace
{

int siteGroundHeight(World* world, int x, int z)
{
    if (world->chunkProvider == nullptr || !world->chunkProvider->chunkExists(x >> 4, z >> 4))
    {
        return -1;
    }
    const int height = world->getHeightValue(x, z);
    if (height <= 1 || height > world->worldHeight)
    {
        return -1;
    }
    for (int y = height - 1; y > 0; y--)
    {
        Material* material = world->getBlockMaterial(x, y, z);
        if (material == nullptr)
        {
            return -1;
        }
        if (material == Material::ice || material->getIsLiquid())
        {
            return -1;
        }
        if (material->getIsSolid())
        {
            return y;
        }
    }
    return -1;
}

} // namespace

WorldGenHouse::WorldGenHouse()
{
}

bool WorldGenHouse::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    (void)j;

    if (world == nullptr || world->worldProvider == nullptr)
    {
        return false;
    }

    int w = random.nextInt(7) + 7;
    int h = 4 + random.nextInt(3) / 2;
    int d = random.nextInt(7) + 7;

    int x0 = i - w / 2;
    int z0 = k - d / 2;

    const int doorSide = random.nextInt(4);
    if (doorSide < 2)
    {
        d += 2;
    }
    else
    {
        w += 2;
    }

    std::vector<int> ground(static_cast<std::size_t>(w) * static_cast<std::size_t>(d), -1);
    int lowest = world->worldHeight;
    int highest = -1;
    for (int xx = 0; xx < w; xx++)
    {
        for (int zz = 0; zz < d; zz++)
        {
            const int columnGround = siteGroundHeight(world, x0 + xx, z0 + zz);
            if (columnGround < 0)
            {
                return false;
            }
            ground[static_cast<std::size_t>(xx) * static_cast<std::size_t>(d) + static_cast<std::size_t>(zz)] = columnGround;
            if (columnGround < lowest)
            {
                lowest = columnGround;
            }
            if (columnGround > highest)
            {
                highest = columnGround;
            }
        }
    }

    if (highest - lowest > 3 || highest + h + 4 >= world->worldHeight)
    {
        return false;
    }

    const int y0 = highest + 1;
    for (int xx = 0; xx < w; xx++)
    {
        for (int zz = 0; zz < d; zz++)
        {
            const int columnGround = ground[static_cast<std::size_t>(xx) * static_cast<std::size_t>(d) + static_cast<std::size_t>(zz)];
            for (int yy = columnGround + 1; yy < y0; yy++)
            {
                world->setBlock(x0 + xx, yy, z0 + zz, Block::cobblestone->blockID);
            }
            // Clear snow, plants and tree limbs off the build pad so the door
            // and the windows are not buried.
            for (int yy = y0; yy <= y0 + 1; yy++)
            {
                if (world->getBlockId(x0 + xx, yy, z0 + zz) != 0)
                {
                    world->setBlock(x0 + xx, yy, z0 + zz, 0);
                }
            }
        }
    }

    if (doorSide == 0)
    {
        x0++;
        w--;
    }
    else if (doorSide == 1)
    {
        w--;
    }
    else if (doorSide == 2)
    {
        z0++;
        d--;
    }
    else if (doorSide == 3)
    {
        d--;
    }

    const int xx0 = x0;
    const int xx1 = x0 + w - 1;
    const int zz0 = z0;
    const int zz1 = z0 + d - 1;
    int innerX0 = xx0;
    int innerX1 = xx1;
    int innerZ0 = zz0;
    int innerZ1 = zz1;
    if (doorSide >= 2)
    {
        innerX0++;
        innerX1--;
    }
    else
    {
        innerZ0++;
        innerZ1--;
    }

    for (int xx = x0; xx < x0 + w; xx++)
    {
        for (int zz = z0; zz < z0 + d; zz++)
        {
            const int ho = h;

            int d1 = zz - z0;
            int d2 = (z0 + d - 1) - zz;
            if (doorSide < 2)
            {
                d1 = xx - x0;
                d2 = (x0 + w - 1) - xx;
            }

            if (d2 < d1)
            {
                d1 = d2;
            }
            h += d1;
            // Keep the roof (and the door's upper half) under the ceiling.
            const int headroom = world->worldHeight - 1 - y0;
            if (h > headroom)
            {
                h = headroom;
            }
            for (int yy = y0 - 1; yy < y0 + h; yy++)
            {
                int material = -1;
                if (yy == y0 + h - 1)
                {
                    material = Block::planks->blockID;
                }
                else if (xx >= innerX0 && xx <= innerX1 && zz >= innerZ0 && zz <= innerZ1)
                {
                    material = 0;
                    if (yy == y0 - 1 || yy == y0 + h - 1 || xx == innerX0 || zz == innerZ0 || xx == innerX1 || zz == innerZ1)
                    {
                        if (yy <= y0 + random.nextInt(3))
                        {
                            material = Block::cobblestoneMossy->blockID;
                        }
                        else
                        {
                            material = Block::cobblestone->blockID;
                        }
                    }
                }

                if (material >= 0)
                {
                    world->setBlock(xx, yy, zz, material);
                }
            }
            h = ho;
        }
    }
    {
        int xx = x0 + random.nextInt(w - 4) + 2;
        int zz = z0 + random.nextInt(d - 4) + 2;
        if (doorSide == 0)
        {
            xx = x0;
        }
        if (doorSide == 1)
        {
            xx = x0 + w - 1;
        }
        if (doorSide == 2)
        {
            zz = z0;
        }
        if (doorSide == 3)
        {
            zz = z0 + d - 1;
        }
        world->setBlock(xx, y0, zz, 0);
        world->setBlock(xx, y0 + 1, zz, 0);

        int dir = 0;
        if (doorSide == 0)
        {
            dir = 0;
        }
        if (doorSide == 2)
        {
            dir = 1;
        }
        if (doorSide == 1)
        {
            dir = 2;
        }
        if (doorSide == 3)
        {
            dir = 3;
        }

        ItemDoor::placeDoorBlock(world, xx, y0, zz, dir, Block::doorWood);
    }

    for (int n = 0; n < (w * 2 + d * 2) * 3; n++)
    {
        int xx = x0 + random.nextInt(w - 4) + 2;
        int zz = z0 + random.nextInt(d - 4) + 2;
        const int side = random.nextInt(4);

        if (side == 0)
        {
            xx = innerX0;
        }
        if (side == 1)
        {
            xx = innerX1;
        }
        if (side == 2)
        {
            zz = innerZ0;
        }
        if (side == 3)
        {
            zz = innerZ1;
        }

        if (world->isBlockNormalCube(xx, y0 + 1, zz))
        {
            int count = 0;
            if (world->isBlockNormalCube(xx - 1, y0 + 1, zz) && world->isBlockNormalCube(xx + 1, y0 + 1, zz))
            {
                count++;
            }
            if (world->isBlockNormalCube(xx, y0 + 1, zz - 1) && world->isBlockNormalCube(xx, y0 + 1, zz + 1))
            {
                count++;
            }
            if (count == 1)
            {
                world->setBlock(xx, y0 + 1, zz, Block::glass->blockID);
            }
        }
    }

    const int ww = innerX1 - innerX0;
    const int dd = innerZ1 - innerZ0;
    for (int n = 0; n < (ww * 2 + dd * 2); n++)
    {
        const int xx = innerX0 + random.nextInt(ww - 1) + 1;
        const int zz = innerZ0 + random.nextInt(dd - 1) + 1;

        if (world->getBlockId(xx, y0 + 2, zz) == 0)
        {
            int count = 0;
            if (world->isBlockNormalCube(xx - 1, y0 + 2, zz))
            {
                count++;
            }
            if (world->isBlockNormalCube(xx + 1, y0 + 2, zz))
            {
                count++;
            }
            if (world->isBlockNormalCube(xx, y0 + 2, zz - 1))
            {
                count++;
            }
            if (world->isBlockNormalCube(xx, y0 + 2, zz + 1))
            {
                count++;
            }
            if (count == 1)
            {
                world->setBlock(xx, y0 + 2, zz, Block::torchWood->blockID);
            }
        }
    }

    EntityPigZombie* pigman = new EntityPigZombie(world);
    pigman->setLocationAndAngles(x0 + w / 2.0 + 0.5, y0 + 0.5, z0 + d / 2.0 + 0.5, 0.0f, 0.0f);
    if (!world->spawnEntityInWorld(pigman))
    {
        delete pigman;
    }

    return true;
}

} // namespace RevisionEngine
