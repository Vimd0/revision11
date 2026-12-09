#include "world/level/levelgen/structure/ComponentNetherBridgeThrone.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeThrone::pieceClassTag = 12;

ComponentNetherBridgeThrone::ComponentNetherBridgeThrone(int i, RevisionEngine::util::Random&, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i), field_40027_a(false)
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeThrone::buildComponent(StructureComponent*, std::vector<StructureComponent*>&, RevisionEngine::util::Random&)
{
}

ComponentNetherBridgeThrone* ComponentNetherBridgeThrone::func_40026_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -2, 0, 0, 7, 8, 9, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeThrone(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeThrone::addComponentParts(World* world, RevisionEngine::util::Random&, StructureBoundingBox structureboundingbox)
{
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 6, 7, 7, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 1, 0, 0, 5, 1, 7, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 2, 1, 5, 2, 7, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 3, 2, 5, 3, 7, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 4, 3, 5, 4, 7, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 2, 0, 1, 4, 2, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 5, 2, 0, 5, 4, 2, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 5, 2, 1, 5, 3, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 5, 5, 2, 5, 5, 3, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 5, 3, 0, 5, 8, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 5, 3, 6, 5, 8, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 5, 8, 5, 5, 8, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    placeBlockAtCurrentPosition(world, Block::netherFence->blockID, 0, 1, 6, 3, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::netherFence->blockID, 0, 5, 6, 3, structureboundingbox);
    fillWithBlocks(world, structureboundingbox, 0, 6, 3, 0, 6, 8, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 6, 3, 6, 6, 8, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 6, 8, 5, 7, 8, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 2, 8, 8, 4, 8, 8, Block::netherFence->blockID, Block::netherFence->blockID, false);
    if (!field_40027_a)
    {
        int i = getYWithOffset(5);
        int k = getXWithOffset(3, 5);
        int i1 = getZWithOffset(3, 5);
        if (structureboundingbox.isVecInside(k, i, i1))
        {
            field_40027_a = true;
            world->setBlockWithNotify(k, i, i1, Block::mobSpawner->blockID);
            TileEntityMobSpawner* tileentitymobspawner = static_cast<TileEntityMobSpawner*>(world->getBlockTileEntity(k, i, i1));
            if (tileentitymobspawner != nullptr)
            {
                tileentitymobspawner->setMobID("Blaze");
            }
        }
    }
    for (int j = 0; j <= 6; j++)
    {
        for (int l = 0; l <= 6; l++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, j, -1, l, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
