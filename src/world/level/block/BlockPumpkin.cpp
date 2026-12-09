#include "world/level/block/BlockPumpkin.h"

#include "world/level/block/Block.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntitySnowman.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockPumpkin::BlockPumpkin(int i, int j, bool flag) : Block(i, Material::pumpkin)
{
    blockIndexInTexture = j;
    setTickOnLoad(true);
    blockType = flag;
}

int BlockPumpkin::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    if (i == 0)
    {
        return blockIndexInTexture;
    }
    int k = blockIndexInTexture + 1 + 16;
    if (blockType)
    {
        k++;
    }
    if (j == 2 && i == 2)
    {
        return k;
    }
    if (j == 3 && i == 5)
    {
        return k;
    }
    if (j == 0 && i == 3)
    {
        return k;
    }
    if (j == 1 && i == 4)
    {
        return k;
    }
    else
    {
        return blockIndexInTexture + 16;
    }
}

int BlockPumpkin::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    if (i == 0)
    {
        return blockIndexInTexture;
    }
    if (i == 3)
    {
        // Java 1.5.2 renders items through getIcon(side, 0), so the front face
        // must honour blockType and show pumpkin for a lit pumpkin.
        int k = blockIndexInTexture + 1 + 16;
        if (blockType)
        {
            k++;
        }
        return k;
    }
    else
    {
        return blockIndexInTexture + 16;
    }
}

void BlockPumpkin::onBlockAdded(World* world, int i, int j, int k)
{
    Block::onBlockAdded(world, i, j, k);
    if (world->getBlockId(i, j - 1, k) == Block::blockSnow->blockID && world->getBlockId(i, j - 2, k) == Block::blockSnow->blockID)
    {
        if (!world->multiplayerWorld)
        {
            world->setBlockWithNotify(i, j, k, 0);
            world->setBlockWithNotify(i, j - 1, k, 0);
            world->setBlockWithNotify(i, j - 2, k, 0);
            EntitySnowman* entitysnowman = new EntitySnowman(world);
            entitysnowman->setLocationAndAngles((double)i + 0.5, (double)j - 1.95, (double)k + 0.5, 0.0f, 0.0f);
            world->spawnEntityInWorld(entitysnowman);
        }
        for (int l = 0; l < 120; l++)
        {
            world->spawnParticle("snowshovel", (double)i + world->rand->nextDouble(), (double)(j - 2) + world->rand->nextDouble() * 2.5, (double)k + world->rand->nextDouble(), 0.0, 0.0, 0.0);
        }
    }
}

bool BlockPumpkin::canPlaceBlockAt(World* world, int i, int j, int k)
{
    int l = world->getBlockId(i, j, k);
    return (l == 0 || Block::blocksList[l]->blockMaterial->getIsGroundCover()) && world->isBlockNormalCube(i, j - 1, k);
}

void BlockPumpkin::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 2.5) & 3;
    world->setBlockMetadataWithNotify(i, j, k, l);
}

} // namespace RevisionEngine
