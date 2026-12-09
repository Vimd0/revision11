#include "world/level/levelgen/structure/ComponentNetherBridgeCrossing2.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentNetherBridgeCrossing2::pieceClassTag = 10;

ComponentNetherBridgeCrossing2::ComponentNetherBridgeCrossing2(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentNetherBridgeCrossing2::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_40022_a((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 1, 0, true);
    func_40019_b((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 0, 1, true);
    func_40016_c((ComponentNetherBridgeStartPiece*)structurecomponent, list, random, 0, 1, true);
}

ComponentNetherBridgeCrossing2* ComponentNetherBridgeCrossing2::func_40025_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, 0, 0, 5, 7, 5, l);
    if (!func_40021_a(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentNetherBridgeCrossing2(i1, random, structureboundingbox, l);
    }
}

bool ComponentNetherBridgeCrossing2::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 4, 1, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 4, 5, 4, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 0, 0, 5, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 2, 0, 4, 5, 0, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 2, 4, 0, 5, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 2, 4, 4, 5, 4, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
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
