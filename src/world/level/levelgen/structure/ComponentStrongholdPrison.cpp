#include "world/level/levelgen/structure/ComponentStrongholdPrison.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdPrison::pieceClassTag = 0;

ComponentStrongholdPrison::ComponentStrongholdPrison(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_35064_a(getRandomDoor(random))
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdPrison::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_35028_a(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
}

ComponentStronghold* ComponentStrongholdPrison::func_35063_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 9, 5, 11, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdPrison(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdPrison::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    else
    {
        fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 8, 4, 10, true, random, StructureStrongholdPieces::getStrongholdStones());
        placeDoor(world, random, structureboundingbox, field_35064_a, 1, 1, 0);
        fillWithBlocks(world, structureboundingbox, 1, 1, 10, 3, 3, 10, 0, 0, false);
        fillWithRandomizedBlocks(world, structureboundingbox, 4, 1, 1, 4, 3, 1, false, random, StructureStrongholdPieces::getStrongholdStones());
        fillWithRandomizedBlocks(world, structureboundingbox, 4, 1, 3, 4, 3, 3, false, random, StructureStrongholdPieces::getStrongholdStones());
        fillWithRandomizedBlocks(world, structureboundingbox, 4, 1, 7, 4, 3, 7, false, random, StructureStrongholdPieces::getStrongholdStones());
        fillWithRandomizedBlocks(world, structureboundingbox, 4, 1, 9, 4, 3, 9, false, random, StructureStrongholdPieces::getStrongholdStones());
        fillWithBlocks(world, structureboundingbox, 4, 1, 4, 4, 3, 6, Block::fenceIron->blockID, Block::fenceIron->blockID, false);
        fillWithBlocks(world, structureboundingbox, 5, 1, 5, 7, 3, 5, Block::fenceIron->blockID, Block::fenceIron->blockID, false);
        placeBlockAtCurrentPosition(world, Block::fenceIron->blockID, 0, 4, 3, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::fenceIron->blockID, 0, 4, 3, 8, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::doorSteel->blockID, getMetadataWithOffset(Block::doorSteel->blockID, 3), 4, 1, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::doorSteel->blockID, getMetadataWithOffset(Block::doorSteel->blockID, 3) + 8, 4, 2, 2, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::doorSteel->blockID, getMetadataWithOffset(Block::doorSteel->blockID, 3), 4, 1, 8, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::doorSteel->blockID, getMetadataWithOffset(Block::doorSteel->blockID, 3) + 8, 4, 2, 8, structureboundingbox);
        return true;
    }
}

} // namespace RevisionEngine
