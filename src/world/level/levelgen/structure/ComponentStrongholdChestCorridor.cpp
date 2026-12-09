#include "world/level/levelgen/structure/ComponentStrongholdChestCorridor.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/item/Item.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructurePieceTreasure.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdChestCorridor::pieceClassTag = 0;

std::vector<StructurePieceTreasure*>& ComponentStrongholdChestCorridor::getLootTable()
{
    static std::vector<StructurePieceTreasure*> lootTable = {
        new StructurePieceTreasure(Item::enderPearl->shiftedIndex, 0, 1, 1, 10),
        new StructurePieceTreasure(Item::diamond->shiftedIndex, 0, 1, 3, 3),
        new StructurePieceTreasure(Item::ingotIron->shiftedIndex, 0, 1, 5, 10),
        new StructurePieceTreasure(Item::ingotGold->shiftedIndex, 0, 1, 3, 5),
        new StructurePieceTreasure(Item::redstone->shiftedIndex, 0, 4, 9, 5),
        new StructurePieceTreasure(Item::bread->shiftedIndex, 0, 1, 3, 15),
        new StructurePieceTreasure(Item::appleRed->shiftedIndex, 0, 1, 3, 15),
        new StructurePieceTreasure(Item::pickaxeSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::swordSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::plateSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::helmetSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::legsSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::bootsSteel->shiftedIndex, 0, 1, 1, 5),
        new StructurePieceTreasure(Item::appleGold->shiftedIndex, 0, 1, 1, 1)
    };
    return lootTable;
}

ComponentStrongholdChestCorridor::ComponentStrongholdChestCorridor(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_40011_b(getRandomDoor(random)), field_40012_c(false)
{
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdChestCorridor::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    func_35028_a(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
}

ComponentStronghold* ComponentStrongholdChestCorridor::func_40010_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 5, 5, 7, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdChestCorridor(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdChestCorridor::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 4, 4, 6, true, random, StructureStrongholdPieces::getStrongholdStones());
    placeDoor(world, random, structureboundingbox, field_40011_b, 1, 1, 0);
    placeDoor(world, random, structureboundingbox, EnumDoor::OPENING, 1, 1, 6);
    fillWithBlocks(world, structureboundingbox, 3, 1, 2, 3, 1, 4, Block::stoneBrick->blockID, Block::stoneBrick->blockID, false);
    placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 5, 3, 1, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 5, 3, 1, 5, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 5, 3, 2, 2, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 5, 3, 2, 4, structureboundingbox);
    for (int i = 2; i <= 4; i++)
    {
        placeBlockAtCurrentPosition(world, Block::stairSingle->blockID, 5, 2, 1, i, structureboundingbox);
    }

    if (!field_40012_c)
    {
        int j = getYWithOffset(2);
        int k = getXWithOffset(3, 3);
        int l = getZWithOffset(3, 3);
        if (structureboundingbox.isVecInside(k, j, l))
        {
            field_40012_c = true;
            createTreasureChestAtCurrentPosition(world, structureboundingbox, random, 3, 2, 3, getLootTable(), 2 + random.nextInt(2));
        }
    }
    return true;
}

} // namespace RevisionEngine
