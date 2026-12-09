#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor5.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeCorridor5::pieceClassTag = 8;

ComponentNetherBridgeCorridor5::ComponentNetherBridgeCorridor5(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeCorridor5::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_40022_a((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 1, 0, true);
}

ComponentNetherBridgeCorridor5* ComponentNetherBridgeCorridor5::func_40032_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, 0, 0, 5, 7, 5, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeCorridor5(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeCorridor5::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 4, 1, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 4, 5, 4, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 0, 5, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 2, 0, 4, 5, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 1, 0, 4, 1, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 3, 3, 0, 4, 3, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 3, 1, 4, 4, 1, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 3, 3, 4, 4, 3, Block::netherFence->blockID, Block::netherFence->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 6, 0, 4, 6, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    for (int i = 0; i <= 4; i++)
    {
        for (int j = 0; j <= 4; j++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, i, -1, j, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
