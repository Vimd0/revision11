#include "world/level/levelgen/feature/WorldGenDungeons.h"

#include <iostream>

#include "world/level/block/Block.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "world/level/World.h"

namespace RevisionEngine
{

WorldGenDungeons::WorldGenDungeons()
{
}

bool WorldGenDungeons::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    int byte0 = 3;
    int l = random.nextInt(2) + 2;
    int i1 = random.nextInt(2) + 2;
    int j1 = 0;
    for (int k1 = i - l - 1; k1 <= i + l + 1; k1++)
    {
        for (int j2 = j - 1; j2 <= j + byte0 + 1; j2++)
        {
            for (int i3 = k - i1 - 1; i3 <= k + i1 + 1; i3++)
            {
                Material* material = world->getBlockMaterial(k1, j2, i3);
                if (j2 == j - 1 && !material->isSolid())
                {
                    return false;
                }
                if (j2 == j + byte0 + 1 && !material->isSolid())
                {
                    return false;
                }
                if ((k1 == i - l - 1 || k1 == i + l + 1 || i3 == k - i1 - 1 || i3 == k + i1 + 1) && j2 == j && world->isAirBlock(k1, j2, i3) && world->isAirBlock(k1, j2 + 1, i3))
                {
                    j1++;
                }
            }
        }
    }

    if (j1 < 1 || j1 > 5)
    {
        return false;
    }
    for (int l1 = i - l - 1; l1 <= i + l + 1; l1++)
    {
        for (int k2 = j + byte0; k2 >= j - 1; k2--)
        {
            for (int j3 = k - i1 - 1; j3 <= k + i1 + 1; j3++)
            {
                if (l1 == i - l - 1 || k2 == j - 1 || j3 == k - i1 - 1 || l1 == i + l + 1 || k2 == j + byte0 + 1 || j3 == k + i1 + 1)
                {
                    if (k2 >= 0 && !world->getBlockMaterial(l1, k2 - 1, j3)->isSolid())
                    {
                        world->setBlockWithNotify(l1, k2, j3, 0);
                        continue;
                    }
                    if (!world->getBlockMaterial(l1, k2, j3)->isSolid())
                    {
                        continue;
                    }
                    if (k2 == j - 1 && random.nextInt(4) != 0)
                    {
                        world->setBlockWithNotify(l1, k2, j3, Block::cobblestoneMossy->blockID);
                    }
                    else
                    {
                        world->setBlockWithNotify(l1, k2, j3, Block::cobblestone->blockID);
                    }
                }
                else
                {
                    world->setBlockWithNotify(l1, k2, j3, 0);
                }
            }
        }
    }

    for (int i2 = 0; i2 < 2; i2++)
    {
        bool stopChestPlacement = false;
        for (int l2 = 0; l2 < 3; l2++)
        {
            int k3 = (i + random.nextInt(l * 2 + 1)) - l;
            int l3 = j;
            int i4 = (k + random.nextInt(i1 * 2 + 1)) - i1;
            if (!world->isAirBlock(k3, l3, i4))
            {
                continue;
            }
            int j4 = 0;
            if (world->getBlockMaterial(k3 - 1, l3, i4)->isSolid())
            {
                j4++;
            }
            if (world->getBlockMaterial(k3 + 1, l3, i4)->isSolid())
            {
                j4++;
            }
            if (world->getBlockMaterial(k3, l3, i4 - 1)->isSolid())
            {
                j4++;
            }
            if (world->getBlockMaterial(k3, l3, i4 + 1)->isSolid())
            {
                j4++;
            }
            if (j4 != 1)
            {
                continue;
            }
            world->setBlockWithNotify(k3, l3, i4, Block::chest->blockID);
            TileEntityChest* tileentitychest = static_cast<TileEntityChest*>(world->getBlockTileEntity(k3, l3, i4));
            if (tileentitychest == nullptr)
            {
                break;
            }
            int k4 = 0;
            do
            {
                if (k4 >= 8)
                {
                    // Java 1.1's `break label0` leaves the whole chest-position
                    // loop; breaking only the loot loop would place an extra
                    // chest and shift every later decoration's RNG.
                    stopChestPlacement = true;
                    break;
                }
                ItemStack* itemstack = pickCheckLootItem(random);
                if (itemstack != nullptr)
                {
                    tileentitychest->setInventorySlotContents(random.nextInt(tileentitychest->getSizeInventory()), itemstack);
                }
                k4++;
            }
            while (true);
            if (stopChestPlacement)
            {
                break;
            }
        }
    }

    world->setBlockWithNotify(i, j, k, Block::mobSpawner->blockID);
    TileEntityMobSpawner* tileentitymobspawner = static_cast<TileEntityMobSpawner*>(world->getBlockTileEntity(i, j, k));
    if (tileentitymobspawner != nullptr)
    {
        tileentitymobspawner->setMobID(pickMobSpawner(random));
    }
    else
    {
        std::cerr << "Failed to fetch mob spawner entity at (" << i << ", " << j << ", " << k << ")" << std::endl;
    }
    return true;
}

ItemStack* WorldGenDungeons::pickCheckLootItem(RevisionEngine::util::Random& random)
{
    int i = random.nextInt(11);
    if (i == 0)
    {
        return new ItemStack(Item::saddle);
    }
    if (i == 1)
    {
        return new ItemStack(Item::ingotIron, random.nextInt(4) + 1);
    }
    if (i == 2)
    {
        return new ItemStack(Item::bread);
    }
    if (i == 3)
    {
        return new ItemStack(Item::wheat, random.nextInt(4) + 1);
    }
    if (i == 4)
    {
        return new ItemStack(Item::gunpowder, random.nextInt(4) + 1);
    }
    if (i == 5)
    {
        return new ItemStack(Item::silk, random.nextInt(4) + 1);
    }
    if (i == 6)
    {
        return new ItemStack(Item::bucketEmpty);
    }
    if (i == 7 && random.nextInt(100) == 0)
    {
        return new ItemStack(Item::appleGold);
    }
    if (i == 8 && random.nextInt(2) == 0)
    {
        return new ItemStack(Item::redstone, random.nextInt(4) + 1);
    }
    if (i == 9 && random.nextInt(10) == 0)
    {
        return new ItemStack(Item::itemsList[static_cast<std::size_t>(Item::record13->shiftedIndex + random.nextInt(2))]);
    }
    if (i == 10)
    {
        return new ItemStack(Item::dyePowder, 1, 3);
    }
    else
    {
        return nullptr;
    }
}

std::string WorldGenDungeons::pickMobSpawner(RevisionEngine::util::Random& random)
{
    int i = random.nextInt(4);
    if (i == 0)
    {
        return "Skeleton";
    }
    if (i == 1)
    {
        return "Zombie";
    }
    if (i == 2)
    {
        return "Zombie";
    }
    if (i == 3)
    {
        return "Spider";
    }
    else
    {
        return "";
    }
}

} // namespace RevisionEngine
