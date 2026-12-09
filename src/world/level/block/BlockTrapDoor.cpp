#include "world/level/block/BlockTrapDoor.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

BlockTrapDoor::BlockTrapDoor(int i, Material* material) : Block(i, material)
{
    blockIndexInTexture = 84;
    if (material == Material::iron)
    {
        blockIndexInTexture++;
    }
    float f = 0.5f;
    float f1 = 1.0f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, f1, 0.5f + f);
}

bool BlockTrapDoor::isOpaqueCube()
{
    return false;
}

bool BlockTrapDoor::renderAsNormalBlock()
{
    return false;
}

int BlockTrapDoor::getRenderType()
{
    return 0;
}

void BlockTrapDoor::setBlockBoundsForItemRender()
{
    float f = 0.1875f;
    setBlockBounds(0.0f, 0.5f - f / 2.0f, 0.0f, 1.0f, 0.5f + f / 2.0f, 1.0f);
}

void BlockTrapDoor::setBlockBoundsForBlockRender(int i)
{
    float f = 0.1875f;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, f, 1.0f);
    if (isTrapdoorOpen(i))
    {
        if ((i & 3) == 0)
        {
            setBlockBounds(0.0f, 0.0f, 1.0f - f, 1.0f, 1.0f, 1.0f);
        }
        if ((i & 3) == 1)
        {
            setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, f);
        }
        if ((i & 3) == 2)
        {
            setBlockBounds(1.0f - f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        }
        if ((i & 3) == 3)
        {
            setBlockBounds(0.0f, 0.0f, 0.0f, f, 1.0f, 1.0f);
        }
    }
}

RevisionEngine::util::AxisAlignedBB* BlockTrapDoor::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::getSelectedBoundingBoxFromPool(world, i, j, k);
}

RevisionEngine::util::AxisAlignedBB* BlockTrapDoor::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::getCollisionBoundingBoxFromPool(world, i, j, k);
}

void BlockTrapDoor::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    setBlockBoundsForBlockRender(iblockaccess->getBlockMetadata(i, j, k));
}

void BlockTrapDoor::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    blockActivated(world, i, j, k, entityplayer);
}

bool BlockTrapDoor::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (blockMaterial == Material::iron)
    {
        return true;
    }
    else
    {
        int l = world->getBlockMetadata(i, j, k);
        world->setBlockMetadataWithNotify(i, j, k, l ^ 4);
        world->playAuxSFXAtEntity(entityplayer, 1003, i, j, k, 0);
        return true;
    }
}

void BlockTrapDoor::onPoweredBlockChange(World* world, int i, int j, int k, bool flag)
{
    int l = world->getBlockMetadata(i, j, k);
    bool flag1 = (l & 4) > 0;
    if (flag1 == flag)
    {
        return;
    }
    else
    {
        world->setBlockMetadataWithNotify(i, j, k, l ^ 4);
        world->playAuxSFXAtEntity(nullptr, 1003, i, j, k, 0);
    }
}

void BlockTrapDoor::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = i;
    int k1 = k;
    if ((i1 & 3) == 0)
    {
        k1++;
    }
    if ((i1 & 3) == 1)
    {
        k1--;
    }
    if ((i1 & 3) == 2)
    {
        j1++;
    }
    if ((i1 & 3) == 3)
    {
        j1--;
    }
    if (!func_41052_f(world->getBlockId(j1, j, k1)))
    {
        world->setBlockWithNotify(i, j, k, 0);
        dropBlockAsItem(world, i, j, k, i1, 0);
    }
    bool flag = world->isBlockIndirectlyGettingPowered(i, j, k);
    if (flag || l > 0 && Block::blocksList[l]->canProvidePower() || l == 0)
    {
        onPoweredBlockChange(world, i, j, k, flag);
    }
}

RevisionEngine::util::MovingObjectPosition* BlockTrapDoor::collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::collisionRayTrace(world, i, j, k, vec3d, vec3d1);
}

void BlockTrapDoor::onBlockPlaced(World* world, int i, int j, int k, int l)
{
    int byte0 = 0;
    if (l == 2)
    {
        byte0 = 0;
    }
    if (l == 3)
    {
        byte0 = 1;
    }
    if (l == 4)
    {
        byte0 = 2;
    }
    if (l == 5)
    {
        byte0 = 3;
    }
    world->setBlockMetadataWithNotify(i, j, k, byte0);
}

bool BlockTrapDoor::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    if (l == 0)
    {
        return false;
    }
    if (l == 1)
    {
        return false;
    }
    if (l == 2)
    {
        k++;
    }
    if (l == 3)
    {
        k--;
    }
    if (l == 4)
    {
        i++;
    }
    if (l == 5)
    {
        i--;
    }
    return func_41052_f(world->getBlockId(i, j, k));
}

bool BlockTrapDoor::func_41052_f(int i)
{
    if (i <= 0)
    {
        return false;
    }
    else
    {
        Block* block = Block::blocksList[i];
        return block != nullptr && block->blockMaterial->getIsOpaque() && block->renderAsNormalBlock() || block == Block::glowStone;
    }
}

bool BlockTrapDoor::isTrapdoorOpen(int i)
{
    return (i & 4) != 0;
}

} // namespace RevisionEngine
