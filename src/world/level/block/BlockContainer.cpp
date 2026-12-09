#include "world/level/block/BlockContainer.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockContainer::BlockContainer(int i, Material* material) : Block(i, material)
{
    isBlockContainer[static_cast<std::size_t>(blockID)] = true;
}

BlockContainer::BlockContainer(int i, int j, Material* material) : Block(i, j, material)
{
    isBlockContainer[static_cast<std::size_t>(blockID)] = true;
}

TileEntity* BlockContainer::getBlockEntity()
{
    return nullptr;
}

void BlockContainer::onBlockAdded(World* world, int i, int j, int k)
{
    Block::onBlockAdded(world, i, j, k);
    TileEntity* te = getBlockEntity();
    if (te != nullptr)
    {
        world->setBlockTileEntity(i, j, k, te);
    }
}

void BlockContainer::onBlockRemoval(World* world, int i, int j, int k)
{
    Block::onBlockRemoval(world, i, j, k);
    world->removeBlockTileEntity(i, j, k);
}

} // namespace RevisionEngine
