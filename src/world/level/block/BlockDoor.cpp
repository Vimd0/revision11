#include "world/level/block/BlockDoor.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

BlockDoor::BlockDoor(int i, Material* material) : Block(i, material)
{
    blockIndexInTexture = 97;
    if (material == Material::iron)
    {
        blockIndexInTexture++;
    }
    float f = 0.5f;
    float f1 = 1.0f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f1, 0.5f + f);
}

int BlockDoor::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 0 || i == 1)
    {
        return blockIndexInTexture;
    }
    int k = getState(j);
    if ((k == 0 || k == 2) ^ (i <= 3))
    {
        return blockIndexInTexture;
    }
    int l = k / 2 + (i & 1 ^ k);
    l += (j & 4) / 4;
    int i1 = blockIndexInTexture - (j & 8) * 2;
    if ((l & 1) != 0)
    {
        i1 = -i1;
    }
    return i1;
}

bool BlockDoor::isOpaqueCube()
{
    return false;
}

bool BlockDoor::renderAsNormalBlock()
{
    return false;
}

int BlockDoor::getRenderType()
{
    return 7;
}

void BlockDoor::setDoorRotation(int i)
{
    float f = 0.1875f;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 1.0f);
    if (i == 0)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, f);
    }
    if (i == 1)
    {
        setBlockBounds(1.0f - f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    if (i == 2)
    {
        setBlockBounds(0.0f, 0.0f, 1.0f - f, 1.0f, 1.0f, 1.0f);
    }
    if (i == 3)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, f, 1.0f, 1.0f);
    }
}

int BlockDoor::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)random;
    (void)j;
    if ((i & 8) != 0)
    {
        return 0;
    }
    if (blockMaterial == Material::iron)
    {
        return Item::doorSteel->shiftedIndex;
    }
    else
    {
        return Item::doorWood->shiftedIndex;
    }
}

int BlockDoor::getState(int i)
{
    if ((i & 4) == 0)
    {
        return i - 1 & 3;
    }
    else
    {
        return i & 3;
    }
}

bool BlockDoor::isOpen(int i)
{
    return (i & 4) != 0;
}

int BlockDoor::getMobilityFlag()
{
    return 1;
}

RevisionEngine::util::AxisAlignedBB* BlockDoor::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::getSelectedBoundingBoxFromPool(world, i, j, k);
}

RevisionEngine::util::AxisAlignedBB* BlockDoor::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::getCollisionBoundingBoxFromPool(world, i, j, k);
}

void BlockDoor::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    setDoorRotation(getState(iblockaccess->getBlockMetadata(i, j, k)));
}

void BlockDoor::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    blockActivated(world, i, j, k, entityplayer);
}

bool BlockDoor::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (blockMaterial == Material::iron)
    {
        return true;
    }
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) != 0)
    {
        if (world->getBlockId(i, j - 1, k) == blockID)
        {
            blockActivated(world, i, j - 1, k, entityplayer);
        }
        return true;
    }
    if (world->getBlockId(i, j + 1, k) == blockID)
    {
        world->setBlockMetadataWithNotify(i, j + 1, k, (l ^ 4) + 8);
    }
    world->setBlockMetadataWithNotify(i, j, k, l ^ 4);
    world->markBlocksDirty(i, j - 1, k, i, j, k);
    world->playAuxSFXAtEntity(entityplayer, 1003, i, j, k, 0);
    return true;
}

void BlockDoor::onPoweredBlockChange(World* world, int i, int j, int k, bool flag)
{
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) != 0)
    {
        if (world->getBlockId(i, j - 1, k) == blockID)
        {
            onPoweredBlockChange(world, i, j - 1, k, flag);
        }
        return;
    }
    bool flag1 = (world->getBlockMetadata(i, j, k) & 4) > 0;
    if (flag1 == flag)
    {
        return;
    }
    if (world->getBlockId(i, j + 1, k) == blockID)
    {
        world->setBlockMetadataWithNotify(i, j + 1, k, (l ^ 4) + 8);
    }
    world->setBlockMetadataWithNotify(i, j, k, l ^ 4);
    world->markBlocksDirty(i, j - 1, k, i, j, k);
    world->playAuxSFXAtEntity(nullptr, 1003, i, j, k, 0);
}

void BlockDoor::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    if ((i1 & 8) != 0)
    {
        if (world->getBlockId(i, j - 1, k) != blockID)
        {
            world->setBlockWithNotify(i, j, k, 0);
        }
        if (l > 0 && l != blockID)
        {
            onNeighborBlockChange(world, i, j - 1, k, l);
        }
    }
    else
    {
        bool flag = false;
        if (world->getBlockId(i, j + 1, k) != blockID)
        {
            world->setBlockWithNotify(i, j, k, 0);
            flag = true;
        }
        if (!world->isBlockNormalCube(i, j - 1, k))
        {
            world->setBlockWithNotify(i, j, k, 0);
            flag = true;
            if (world->getBlockId(i, j + 1, k) == blockID)
            {
                world->setBlockWithNotify(i, j + 1, k, 0);
            }
        }
        if (flag)
        {
            if (!world->multiplayerWorld)
            {
                dropBlockAsItem(world, i, j, k, i1, 0);
            }
        }
        else
        {
            bool flag1 = world->isBlockIndirectlyGettingPowered(i, j, k) || world->isBlockIndirectlyGettingPowered(i, j + 1, k);
            if ((flag1 || l > 0 && Block::blocksList[l]->canProvidePower() || l == 0) && l != blockID)
            {
                onPoweredBlockChange(world, i, j, k, flag1);
            }
        }
    }
}

RevisionEngine::util::MovingObjectPosition* BlockDoor::collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::collisionRayTrace(world, i, j, k, vec3d, vec3d1);
}

bool BlockDoor::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)i;
    (void)k;
    if (j >= world->worldHeight - 1)
    {
        return false;
    }
    else
    {
        return world->isBlockNormalCube(i, j - 1, k) && Block::canPlaceBlockAt(world, i, j, k) && Block::canPlaceBlockAt(world, i, j + 1, k);
    }
}

} // namespace RevisionEngine
