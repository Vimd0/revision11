#include "world/level/levelgen/structure/ComponentStrongholdStairs.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdCrossing.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdStairs::pieceClassTag = 0;

ComponentStrongholdStairs::ComponentStrongholdStairs(int i, RevisionEngine::util::Random& random, int j, int k) : ComponentStronghold(i), field_35036_a(true), doorType(EnumDoor::OPENING)
{
    coordBaseMode = random.nextInt(4);
    switch (coordBaseMode)
    {
        case 0:
        case 2:
        default:
            boundingBox = StructureBoundingBox(j, 64, k, (j + 5) - 1, 74, (k + 5) - 1);
            break;
    }
}

ComponentStrongholdStairs::ComponentStrongholdStairs(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_35036_a(false), doorType(getRandomDoor(random))
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdStairs::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    if (field_35036_a)
    {
        StructureStrongholdPieces::func_40751_a(&ComponentStrongholdCrossing::pieceClassTag);
    }
    func_35028_a(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
}

ComponentStronghold* ComponentStrongholdStairs::getStrongholdStairsComponent(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -7, 0, 5, 11, 5, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdStairs(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdStairs::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    else
    {
        if (!field_35036_a)
        {
        }
        fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 4, 10, 4, true, random, StructureStrongholdPieces::getStrongholdStones());
        placeDoor(world, random, structureboundingbox, doorType, 1, 7, 0);
        placeDoor(world, random, structureboundingbox, EnumDoor::OPENING, 1, 1, 4);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 6, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 5, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 1, 6, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 5, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 4, 3, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 1, 5, 3, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 4, 3, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 3, 3, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 3, 4, 3, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 3, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 2, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 3, 3, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 2, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 1, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 1, 2, 1, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 1, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 0, 1, 1, 3, structureboundingbox);
        return true;
    }
}

} // namespace RevisionEngine
