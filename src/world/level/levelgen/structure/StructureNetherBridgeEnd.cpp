#include "world/level/levelgen/structure/StructureNetherBridgeEnd.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/World.h"
#include "util/Random.h"

#include <cstdint>

namespace RevisionEngine
{

StructureNetherBridgeEnd::StructureNetherBridgeEnd(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentNetherBridgePiece(i), field_40024_a(random.nextInt())
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void StructureNetherBridgeEnd::buildComponent(StructureComponent*, std::vector<StructureComponent*>&, RevisionEngine::util::Random&)
{
}

StructureNetherBridgeEnd* StructureNetherBridgeEnd::func_40023_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox bb = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -3, 0, 5, 10, 8, l);
    if (!func_40021_a(bb) || StructureComponent::getIntersectingStructureComponent(list, bb) != nullptr)
    {
        return nullptr;
    }
    return new StructureNetherBridgeEnd(i1, random, bb, l);
}

bool StructureNetherBridgeEnd::addComponentParts(World* world, RevisionEngine::util::Random&, StructureBoundingBox structureboundingbox)
{
    RevisionEngine::util::Random random1(field_40024_a);
    for (int i = 0; i <= 4; i++)
    {
        for (int j = 3; j <= 4; j++)
        {
            int l1 = random1.nextInt(8);
            fillWithBlocks(world, structureboundingbox, i, j, 0, i, j, l1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        }
    }

    int jj = random1.nextInt(8);
    fillWithBlocks(world, structureboundingbox, 0, 5, 0, 0, 5, jj, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    jj = random1.nextInt(8);
    fillWithBlocks(world, structureboundingbox, 4, 5, 0, 4, 5, jj, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    for (int k = 0; k <= 4; k++)
    {
        int j1 = random1.nextInt(5);
        fillWithBlocks(world, structureboundingbox, k, 2, 0, k, 2, j1, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
    }

    for (int l = 0; l <= 4; l++)
    {
        for (int k1 = 0; k1 <= 1; k1++)
        {
            int i2 = random1.nextInt(3);
            fillWithBlocks(world, structureboundingbox, l, k1, 0, l, k1, i2, Block::netherBrick->blockID, Block::netherBrick->blockID, false);
        }
    }

    return true;
}

} // namespace RevisionEngine
