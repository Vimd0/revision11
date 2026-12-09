#include "world/level/levelgen/structure/ComponentStrongholdCorridor.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentStrongholdCorridor::ComponentStrongholdCorridor(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_35052_a(j != 2 && j != 0 ? structureboundingbox.getXSize() : structureboundingbox.getZSize())
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdCorridor::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    (void)structurecomponent;
    (void)list;
    (void)random;
}

StructureBoundingBox* ComponentStrongholdCorridor::func_35051_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    (void)random;
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 5, 5, 4, l);
    StructureComponent* structurecomponent = StructureComponent::getIntersectingStructureComponent(list, structureboundingbox);
    if (structurecomponent == nullptr)
    {
        return nullptr;
    }
    if (structurecomponent->getBoundingBox().minY == structureboundingbox.minY)
    {
        for (int i1 = 3; i1 >= 1; i1--)
        {
            StructureBoundingBox structureboundingbox1 = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 5, 5, i1 - 1, l);
            if (!structurecomponent->getBoundingBox().intersectsWith(structureboundingbox1))
            {
                return new StructureBoundingBox(StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -1, -1, 0, 5, 5, i1, l));
            }
        }
    }
    return nullptr;
}

bool ComponentStrongholdCorridor::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    for (int i = 0; i < field_35052_a; i++)
    {
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 0, 0, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 0, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 0, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 0, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 4, 0, i, structureboundingbox);
        for (int j = 1; j <= 3; j++)
        {
            placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 0, j, i, structureboundingbox);
            placeBlockAtCurrentPosition(world, 0, 0, 1, j, i, structureboundingbox);
            placeBlockAtCurrentPosition(world, 0, 0, 2, j, i, structureboundingbox);
            placeBlockAtCurrentPosition(world, 0, 0, 3, j, i, structureboundingbox);
            placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 4, j, i, structureboundingbox);
        }

        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 0, 4, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 1, 4, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 2, 4, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 3, 4, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stoneBrick->blockID, 0, 4, 4, i, structureboundingbox);
    }

    return true;
}

} // namespace RevisionEngine
