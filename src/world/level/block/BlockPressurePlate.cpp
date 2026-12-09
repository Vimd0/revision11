#include "world/level/block/BlockPressurePlate.h"

#include "world/level/block/Block.h"
#include "world/level/material/Material.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockPressurePlate::BlockPressurePlate(int i, int j, EnumMobType enummobtype, Material* material) : Block(i, j, material), triggerMobType(enummobtype)
{
    setTickOnLoad(true);
    float f = 0.0625f;
    setBlockBounds(f, 0.0f, f, 1.0f - f, 0.03125f, 1.0f - f);
}

int BlockPressurePlate::tickRate()
{
    return 20;
}

const char* BlockPressurePlate::getClickSound() const
{
    return blockMaterial == Material::wood ? "random.wood click" : "random.click";
}

RevisionEngine::util::AxisAlignedBB* BlockPressurePlate::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

bool BlockPressurePlate::isOpaqueCube()
{
    return false;
}

bool BlockPressurePlate::renderAsNormalBlock()
{
    return false;
}

bool BlockPressurePlate::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)i;
    (void)k;
    return world->isBlockNormalCube(i, j - 1, k) || world->getBlockId(i, j - 1, k) == Block::fence->blockID;
}

void BlockPressurePlate::onBlockAdded(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
}

void BlockPressurePlate::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    bool flag = false;
    if (!world->isBlockNormalCube(i, j - 1, k) && world->getBlockId(i, j - 1, k) != Block::fence->blockID)
    {
        flag = true;
    }
    if (flag)
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

void BlockPressurePlate::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->multiplayerWorld)
    {
        return;
    }
    if (world->getBlockMetadata(i, j, k) == 0)
    {
        return;
    }
    else
    {
        setStateIfMobInteractsWithPlate(world, i, j, k);
        return;
    }
}

void BlockPressurePlate::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)entity;
    if (world->multiplayerWorld)
    {
        return;
    }
    if (world->getBlockMetadata(i, j, k) == 1)
    {
        return;
    }
    else
    {
        setStateIfMobInteractsWithPlate(world, i, j, k);
        return;
    }
}

void BlockPressurePlate::setStateIfMobInteractsWithPlate(World* world, int i, int j, int k)
{
    bool flag = world->getBlockMetadata(i, j, k) == 1;
    bool flag1 = false;
    float f = 0.125f;
    std::vector<Entity*>* list = nullptr;
    if (triggerMobType == EnumMobType::everything)
    {
        list = &world->getEntitiesWithinAABBExcludingEntity(nullptr, RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((double)i + f, j, (double)k + f, (double)(i + 1) - f, (double)j + 0.25, (double)(k + 1) - f));
    }
    if (triggerMobType == EnumMobType::mobs)
    {
        list = &world->getEntitiesWithinAABB<RevisionEngine::EntityLiving>(RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((double)i + f, j, (double)k + f, (double)(i + 1) - f, (double)j + 0.25, (double)(k + 1) - f));
    }
    if (triggerMobType == EnumMobType::players)
    {
        list = &world->getEntitiesWithinAABB<RevisionEngine::EntityPlayer>(RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((double)i + f, j, (double)k + f, (double)(i + 1) - f, (double)j + 0.25, (double)(k + 1) - f));
    }
    if (list != nullptr && list->size() > 0)
    {
        flag1 = true;
    }
    if (flag1 && !flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, 1);
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->markBlocksDirty(i, j, k, i, j, k);
        world->playSoundEffect((double)i + 0.5, (double)j + 0.1, (double)k + 0.5, getClickSound(), 0.3f, 0.6f);
    }
    if (!flag1 && flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, 0);
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->markBlocksDirty(i, j, k, i, j, k);
        world->playSoundEffect((double)i + 0.5, (double)j + 0.1, (double)k + 0.5, getClickSound(), 0.3f, 0.5f);
    }
    if (flag1)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
    }
}

void BlockPressurePlate::onBlockRemoval(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    if (l > 0)
    {
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
    }
    Block::onBlockRemoval(world, i, j, k);
}

void BlockPressurePlate::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    bool flag = iblockaccess->getBlockMetadata(i, j, k) == 1;
    float f = 0.0625f;
    if (flag)
    {
        setBlockBounds(f, 0.0f, f, 1.0f - f, 0.03125f, 1.0f - f);
    }
    else
    {
        setBlockBounds(f, 0.0f, f, 1.0f - f, 0.0625f, 1.0f - f);
    }
}

bool BlockPressurePlate::isPoweringTo(World* world, int i, int j, int k, int l)
{
    (void)l;
    return world->getBlockMetadata(i, j, k) > 0;
}

bool BlockPressurePlate::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    if (world->getBlockMetadata(i, j, k) == 0)
    {
        return false;
    }
    else
    {
        return l == 1;
    }
}

bool BlockPressurePlate::canProvidePower()
{
    return true;
}

void BlockPressurePlate::setBlockBoundsForItemRender()
{
    float f = 0.5f;
    float f1 = 0.125f;
    float f2 = 0.5f;
    setBlockBounds(0.5f - f, 0.5f - f1, 0.5f - f2, 0.5f + f, 0.5f + f1, 0.5f + f2);
}

int BlockPressurePlate::getMobilityFlag()
{
    return 1;
}

} // namespace RevisionEngine
