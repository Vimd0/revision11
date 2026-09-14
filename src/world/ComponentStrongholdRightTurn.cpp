#include "world/ComponentStrongholdRightTurn.h"

#include "block/Block.h"
#include "world/ComponentStrongholdStairs2.h"
#include "world/StructureBoundingBox.h"
#include "world/StructureStrongholdPieces.h"
#include "world/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdRightTurn::pieceClassTag = 0;

ComponentStrongholdRightTurn::ComponentStrongholdRightTurn(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStrongholdLeftTurn(i, random, structureboundingbox, j)
{
}

void ComponentStrongholdRightTurn::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    if (coordBaseMode == 2 || coordBaseMode == 3)
    {
        func_35029_c(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
    }
    else
    {
        func_35032_b(static_cast<ComponentStrongholdStairs2*>(structurecomponent), list, random, 1, 1);
    }
}

bool ComponentStrongholdRightTurn::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 4, 4, 4, true, random, StructureStrongholdPieces::getStrongholdStones());
    placeDoor(world, random, structureboundingbox, field_35046_a, 1, 1, 0);
    if (coordBaseMode == 2 || coordBaseMode == 3)
    {
        fillWithBlocks(world, structureboundingbox, 4, 1, 1, 4, 3, 3, 0, 0, false);
    }
    else
    {
        fillWithBlocks(world, structureboundingbox, 0, 1, 1, 0, 3, 3, 0, 0, false);
    }
    return true;
}

} // namespace RevisionEngine
