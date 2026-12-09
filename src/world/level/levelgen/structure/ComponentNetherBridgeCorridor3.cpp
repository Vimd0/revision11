#include "world/level/levelgen/structure/ComponentNetherBridgeCorridor3.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

#include <algorithm>

namespace RevisionEngine
{

const int ComponentNetherBridgeCorridor3::pieceClassTag = 6;

ComponentNetherBridgeCorridor3::ComponentNetherBridgeCorridor3(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeCorridor3::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_40022_a((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 1, 0, true);
}

ComponentNetherBridgeCorridor3* ComponentNetherBridgeCorridor3::func_40042_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -7, 0, 5, 14, 10, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeCorridor3(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeCorridor3::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    int i = getMetadataWithOffset(Block::stairsNetherBrick->blockID, 2);
    for (int j = 0; j <= 9; j++)
    {
        int k = std::max(1, 7 - j);
        int l = std::min(std::max(k + 5, 14 - j), 13);
        int i1 = j;
        fillWithBlocks(world, structureboundingbox, 0, 0, i1, 4, k, i1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        fillWithBlocks(world, structureboundingbox, 1, k + 1, i1, 3, l - 1, i1, 0, 0, false);
        if (j <= 6)
        {
            placeBlockAtCurrentPosition(world, Block::stairsNetherBrick->blockID, i, 1, k + 1, i1, structureboundingbox);
            placeBlockAtCurrentPosition(world, Block::stairsNetherBrick->blockID, i, 2, k + 1, i1, structureboundingbox);
            placeBlockAtCurrentPosition(world, Block::stairsNetherBrick->blockID, i, 3, k + 1, i1, structureboundingbox);
        }
        fillWithBlocks(world, structureboundingbox, 0, l, i1, 4, l, i1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        fillWithBlocks(world, structureboundingbox, 0, k + 1, i1, 0, l - 1, i1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        fillWithBlocks(world, structureboundingbox, 4, k + 1, i1, 4, l - 1, i1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        if ((j & 1) == 0)
        {
            fillWithBlocks(world, structureboundingbox, 0, k + 2, i1, 0, k + 3, i1, Block::netherFence->blockID, Block::netherFence->blockID, false);
            fillWithBlocks(world, structureboundingbox, 4, k + 2, i1, 4, k + 3, i1, Block::netherFence->blockID, Block::netherFence->blockID, false);
        }
        for (int j1 = 0; j1 <= 4; j1++)
        {
            fillCurrentPositionBlocksDownwards(world, Block::netherBrick->blockID, 0, j1, -1, i1, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
