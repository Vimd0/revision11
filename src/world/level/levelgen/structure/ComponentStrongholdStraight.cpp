#include "world/level/levelgen/structure/ComponentStrongholdStraight.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdStraight::pieceClassTag = 0;

ComponentStrongholdStraight::ComponentStrongholdStraight(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_35050_a(getRandomDoor(random)), field_35048_b(random.nextInt(2) == 0), field_35049_c(random.nextInt(2) == 0)
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdStraight::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_35028_a(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
    if (field_35048_b)
    {
        func_35032_b(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 2);
    }
    if (field_35049_c)
    {
        func_35029_c(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 2);
    }
}

ComponentStronghold* ComponentStrongholdStraight::func_35047_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 5, 5, 7, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdStraight(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdStraight::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 4, 4, 6, true, random, StructureStrongholdPieces::getStrongholdStones());
    placeDoor(world, random, structureboundingbox, field_35050_a, 1, 1, 0);
    placeDoor(world, random, structureboundingbox, EnumDoor::OPENING, 1, 1, 6);
    randomlyPlaceBlock(world, structureboundingbox, random, 0.1f, 1, 2, 1, Block::torchWood->blockID, 0);
    randomlyPlaceBlock(world, structureboundingbox, random, 0.1f, 3, 2, 1, Block::torchWood->blockID, 0);
    randomlyPlaceBlock(world, structureboundingbox, random, 0.1f, 1, 2, 5, Block::torchWood->blockID, 0);
    randomlyPlaceBlock(world, structureboundingbox, random, 0.1f, 3, 2, 5, Block::torchWood->blockID, 0);
    if (field_35048_b)
    {
        fillWithBlocks(world, structureboundingbox, 0, 1, 2, 0, 3, 4, 0, 0, false);
    }
    if (field_35049_c)
    {
        fillWithBlocks(world, structureboundingbox, 4, 1, 2, 4, 3, 4, 0, 0, false);
    }
    return true;
}

} // namespace RevisionEngine
