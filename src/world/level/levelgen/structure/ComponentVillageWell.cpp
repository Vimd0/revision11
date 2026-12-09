#include "world/level/levelgen/structure/ComponentVillageWell.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentVillageStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureVillagePieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentVillageWell::ComponentVillageWell(int i, RevisionEngine::util::Random& random, int j, int k) : ComponentVillage(i), field_35104_a(true), averageGroundLevel(-1)
{
    coordBaseMode = random.nextInt(4);
    switch (coordBaseMode)
    {
        case 0:
        case 2:
            boundingBox = StructureBoundingBox(j, 64, k, (j + 6) - 1, 78, (k + 6) - 1);
            break;

        default:
            boundingBox = StructureBoundingBox(j, 64, k, (j + 6) - 1, 78, (k + 6) - 1);
            break;
    }
}

void ComponentVillageWell::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX - 1, boundingBox.maxY - 4, boundingBox.minZ + 1, 1, getComponentType());
    StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.maxX + 1, boundingBox.maxY - 4, boundingBox.minZ + 1, 3, getComponentType());
    StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX + 1, boundingBox.maxY - 4, boundingBox.minZ - 1, 2, getComponentType());
    StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX + 1, boundingBox.maxY - 4, boundingBox.maxZ + 1, 0, getComponentType());
}

bool ComponentVillageWell::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (averageGroundLevel < 0)
    {
        averageGroundLevel = getAverageGroundLevel(world, structureboundingbox);
        if (averageGroundLevel < 0)
        {
            return true;
        }
        boundingBox.offset(0, (averageGroundLevel - boundingBox.maxY) + 3, 0);
    }
    if (!field_35104_a)
{
    }
    fillWithBlocks(world, structureboundingbox, 1, 0, 1, 4, 12, 4, Block::cobblestone->blockID, Block::waterMoving->blockID, false);
    placeBlockAtCurrentPosition(world, 0, 0, 2, 12, 2, structureboundingbox);
    placeBlockAtCurrentPosition(world, 0, 0, 3, 12, 2, structureboundingbox);
    placeBlockAtCurrentPosition(world, 0, 0, 2, 12, 3, structureboundingbox);
    placeBlockAtCurrentPosition(world, 0, 0, 3, 12, 3, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 13, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 14, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 4, 13, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 4, 14, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 13, 4, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 14, 4, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 4, 13, 4, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 4, 14, 4, structureboundingbox);
    fillWithBlocks(world, structureboundingbox, 1, 15, 1, 4, 15, 4, Block::cobblestone->blockID, Block::cobblestone->blockID, false);
    for (int i = 0; i <= 5; i++)
    {
        for (int j = 0; j <= 5; j++)
        {
            if (j == 0 || j == 5 || i == 0 || i == 5)
            {
                placeBlockAtCurrentPosition(world, Block::gravel->blockID, 0, j, 11, i, structureboundingbox);
                clearCurrentPositionBlocksUpwards(world, j, 12, i, structureboundingbox);
            }
        }
    }

    return true;
}

} // namespace RevisionEngine
