#include "world/level/levelgen/structure/StructureMineshaftPieces.h"

#include <cstdlib>

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentMineshaftCorridor.h"
#include "world/level/levelgen/structure/ComponentMineshaftCross.h"
#include "world/level/levelgen/structure/ComponentMineshaftStairs.h"
#include "world/item/Item.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "util/Random.h"

namespace RevisionEngine
{

std::vector<StructurePieceTreasure*>& StructureMineshaftPieces::getTreasurePieces()
{
    static std::vector<StructurePieceTreasure*> lootArray = {
        new StructurePieceTreasure(Item::ingotIron->shiftedIndex, 0, 1, 5, 10),
        new StructurePieceTreasure(Item::ingotGold->shiftedIndex, 0, 1, 3, 5),
        new StructurePieceTreasure(Item::redstone->shiftedIndex, 0, 4, 9, 5),
        new StructurePieceTreasure(Item::dyePowder->shiftedIndex, 4, 4, 9, 5),
        new StructurePieceTreasure(Item::diamond->shiftedIndex, 0, 1, 2, 3),
        new StructurePieceTreasure(Item::coal->shiftedIndex, 0, 3, 8, 10),
        new StructurePieceTreasure(Item::bread->shiftedIndex, 0, 1, 3, 15),
        new StructurePieceTreasure(Item::pickaxeSteel->shiftedIndex, 0, 1, 1, 1),
        new StructurePieceTreasure(Block::rail->blockID, 0, 4, 8, 1),
        new StructurePieceTreasure(Item::melonSeeds->shiftedIndex, 0, 2, 4, 10),
        new StructurePieceTreasure(Item::pumpkinSeeds->shiftedIndex, 0, 2, 4, 10)
    };
    return lootArray;
}

StructureComponent* StructureMineshaftPieces::getRandomComponent(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    int j1 = random.nextInt(100);
    if (j1 >= 80)
    {
        StructureBoundingBox* structureboundingbox = ComponentMineshaftCross::func_35071_a(list, random, i, j, k, l);
        if (structureboundingbox != nullptr)
        {
            return new ComponentMineshaftCross(i1, random, *structureboundingbox, l);
        }
    }
    else if (j1 >= 70)
    {
        StructureBoundingBox* structureboundingbox1 = ComponentMineshaftStairs::func_35027_a(list, random, i, j, k, l);
        if (structureboundingbox1 != nullptr)
        {
            return new ComponentMineshaftStairs(i1, random, *structureboundingbox1, l);
        }
    }
    else
    {
        StructureBoundingBox* structureboundingbox2 = ComponentMineshaftCorridor::func_35066_a(list, random, i, j, k, l);
        if (structureboundingbox2 != nullptr)
        {
            return new ComponentMineshaftCorridor(i1, random, *structureboundingbox2, l);
        }
    }
    return nullptr;
}

StructureComponent* StructureMineshaftPieces::getNextMineShaftComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    if (i1 > 8)
    {
        return nullptr;
    }
    if (std::abs(i - structurecomponent->getBoundingBox().minX) > 80 || std::abs(k - structurecomponent->getBoundingBox().minZ) > 80)
    {
        return nullptr;
    }
    StructureComponent* structurecomponent1 = getRandomComponent(list, random, i, j, k, l, i1 + 1);
    if (structurecomponent1 != nullptr)
    {
        list.push_back(structurecomponent1);
        structurecomponent1->buildComponent(structurecomponent, list, random);
    }
    return structurecomponent1;
}

StructureComponent* StructureMineshaftPieces::getNextComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    return getNextMineShaftComponent(structurecomponent, list, random, i, j, k, l, i1);
}

} // namespace RevisionEngine
