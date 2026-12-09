#include "world/level/levelgen/structure/ComponentNetherBridgeStraight.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeStraight::pieceClassTag = 1;

ComponentNetherBridgeStraight::ComponentNetherBridgeStraight(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeStraight::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_40022_a((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 1, 3, false);
}

ComponentNetherBridgeStraight* ComponentNetherBridgeStraight::func_40029_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -3, 0, 5, 10, 19, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeStraight(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeStraight::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    fillWithBlocks(world, structureboundingbox, 0, 3, 0, 4, 4, 18, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 5, 0, 3, 7, 18, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 5, 0, 0, 5, 18, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 5, 0, 4, 5, 18, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 4, 2, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 13, 4, 2, 18, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 4, 1, 3, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 0, 15, 4, 1, 18, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    for (int i = 0; i <= 4; i++)
    {
        for (int j = 0; j <= 2; j++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, i, -1, j, structureboundingbox);
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, i, -1, 18 - j, structureboundingbox);
        }
    }

    fillWithBlocks(world, structureboundingbox, 0, 1, 1, 0, 4, 1, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 4, 0, 4, 4, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 14, 0, 4, 14, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 1, 17, 0, 4, 17, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 1, 1, 4, 4, 1, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 3, 4, 4, 4, 4, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 3, 14, 4, 4, 14, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 1, 17, 4, 4, 17, Block::netherFence->blockID, Block::netherFence->blockID, false);
    return true;
}

} // namespace RevisionEngine
