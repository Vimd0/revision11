#include "world/level/levelgen/structure/ComponentNetherBridgeStairs.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeStairs::pieceClassTag = 9;

ComponentNetherBridgeStairs::ComponentNetherBridgeStairs(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeStairs::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_40016_c((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 6, 2, false);
}

ComponentNetherBridgeStairs* ComponentNetherBridgeStairs::func_40031_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -2, 0, 0, 7, 11, 7, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeStairs(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeStairs::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 6, 1, 6, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 6, 10, 6, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 1, 8, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 5, 2, 0, 6, 8, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 1, 0, 8, 6, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 2, 1, 6, 8, 6, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 2, 6, 5, 8, 6, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 2, 0, 5, 4, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 3, 2, 6, 5, 2, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 3, 4, 6, 5, 4, Block::netherFence->blockID, Block::netherFence->blockID, false);
    placeBlockAtCurrentPosition(world, Block::netherBrick->blockID, 0, 5, 2, 5, structureboundingbox);
    fillWithBlocks(world, structureboundingbox, 4, 2, 5, 4, 3, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 3, 2, 5, 3, 4, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 2, 2, 5, 2, 5, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 2, 5, 1, 6, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 7, 1, 5, 7, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 8, 2, 6, 8, 4, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 2, 6, 0, 4, 8, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 2, 5, 0, 4, 5, 0, Block::netherFence->blockID, Block::netherFence->blockID, false);
    for (int i = 0; i <= 6; i++)
    {
        for (int j = 0; j <= 6; j++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, i, -1, j, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
