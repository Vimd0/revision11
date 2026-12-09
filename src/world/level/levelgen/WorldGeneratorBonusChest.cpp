#include "world/level/levelgen/WorldGeneratorBonusChest.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockLeaves.h"
#include "util/weighted/WeightedRandomChestContent.h"
#include "world/inventory/IInventory.h"
#include "world/item/ItemStack.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "util/Random.h"
#include "world/level/World.h"

namespace RevisionEngine
{

WorldGeneratorBonusChest::WorldGeneratorBonusChest(const std::vector<WeightedRandomChestContent*>& content, int itemsToGenerate) : theBonusChestGenerator(content), itemsToGenerateInBonusChest(itemsToGenerate)
{
}

bool WorldGeneratorBonusChest::generate(World* world, util::Random& random, int x, int y, int z)
{
    int id = world->getBlockId(x, y, z);
    while ((id == 0 || id == Block::leaves->blockID) && y > 1)
    {
        --y;
        id = world->getBlockId(x, y, z);
    }

    if (y < 1)
    {
        return false;
    }
    y++;

    for (int attempt = 0; attempt < 4; attempt++)
    {
        const int px = x + random.nextInt(4) - random.nextInt(4);
        const int py = y + random.nextInt(3) - random.nextInt(3);
        const int pz = z + random.nextInt(4) - random.nextInt(4);

        if (world->isAirBlock(px, py, pz) && world->doesBlockHaveSolidTopSurface(px, py - 1, pz))
        {
            world->setBlock(px, py, pz, Block::chest->blockID);
            auto* tileEntity = dynamic_cast<TileEntityChest*>(world->getBlockTileEntity(px, py, pz));
            if (tileEntity != nullptr)
            {
                WeightedRandomChestContent::generateChestContents(random, theBonusChestGenerator, tileEntity, itemsToGenerateInBonusChest);
            }

            // Torches on adjacent solid faces.
            if (world->isAirBlock(px - 1, py, pz) && world->doesBlockHaveSolidTopSurface(px - 1, py - 1, pz))
            {
                world->setBlock(px - 1, py, pz, Block::torchWood->blockID);
            }
            if (world->isAirBlock(px + 1, py, pz) && world->doesBlockHaveSolidTopSurface(px - 1, py - 1, pz))
            {
                world->setBlock(px + 1, py, pz, Block::torchWood->blockID);
            }
            if (world->isAirBlock(px, py, pz - 1) && world->doesBlockHaveSolidTopSurface(px - 1, py - 1, pz))
            {
                world->setBlock(px, py, pz - 1, Block::torchWood->blockID);
            }
            if (world->isAirBlock(px, py, pz + 1) && world->doesBlockHaveSolidTopSurface(px - 1, py - 1, pz))
            {
                world->setBlock(px, py, pz + 1, Block::torchWood->blockID);
            }
            return true;
        }
    }
    return false;
}

} // namespace RevisionEngine
