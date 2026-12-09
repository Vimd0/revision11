#include "world/level/levelgen/structure/ComponentStrongholdStairsStraight.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdStairsStraight::pieceClassTag = 0;

ComponentStrongholdStairsStraight::ComponentStrongholdStairsStraight(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_35054_a(getRandomDoor(random))
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdStairsStraight::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_35028_a(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
}

ComponentStronghold* ComponentStrongholdStairsStraight::func_35053_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -7, 0, 5, 11, 8, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdStairsStraight(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdStairsStraight::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 4, 10, 7, true, random, StructureStrongholdPieces::getStrongholdStones());
    placeDoor(world, random, structureboundingbox, field_35054_a, 1, 7, 0);
    placeDoor(world, random, structureboundingbox, EnumDoor::OPENING, 1, 1, 7);
    int i = getMetadataWithOffset(Block::stairCompactCobblestone->blockID, 2);
    for (int j = 0; j < 6; j++)
    {
        placeBlockAtCurrentPosition(world, Block::stairCompactCobblestone->blockID, i, 1, 6 - j, 1 + j, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairCompactCobblestone->blockID, i, 2, 6 - j, 1 + j, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairCompactCobblestone->blockID, i, 3, 6 - j, 1 + j, structureboundingbox);
        if (j < 5)
        {
            placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 5 - j, 1 + j, structureboundingbox);
            placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 5 - j, 1 + j, structureboundingbox);
            placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 5 - j, 1 + j, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
