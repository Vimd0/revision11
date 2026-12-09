#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor4.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeCorridor4::pieceClassTag = 7;

ComponentNetherBridgeCorridor4::ComponentNetherBridgeCorridor4(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeCorridor4::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    int byte0 = 1;
    if (coordBaseMode == 1 || coordBaseMode == 2)
    {
        byte0 = 5;
    }
    func_40019_b((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 0, byte0, random.nextInt(8) > 0);
    func_40016_c((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 0, byte0, random.nextInt(8) > 0);
}

ComponentNetherBridgeCorridor4* ComponentNetherBridgeCorridor4::func_40039_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -3, 0, 0, 9, 7, 9, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeCorridor4(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeCorridor4::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 8, 1, 8, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 8, 5, 8, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 6, 0, 8, 6, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 2, 5, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 2, 0, 8, 5, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 3, 0, 1, 4, 0, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 7, 3, 0, 7, 4, 0, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 4, 8, 2, 8, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 1, 4, 2, 2, 4, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 6, 1, 4, 7, 2, 4, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 8, 8, 3, 8, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 6, 0, 3, 7, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 8, 3, 6, 8, 3, 7, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 4, 0, 5, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 8, 3, 4, 8, 5, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 3, 5, 2, 5, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 3, 5, 7, 5, 5, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 4, 5, 1, 5, 5, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 7, 4, 5, 7, 5, 5, Block::netherFence->blockID, Block::netherFence->blockID, false);
    for (int i = 0; i <= 5; i++)
    {
        for (int j = 0; j <= 8; j++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, j, -1, i, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
