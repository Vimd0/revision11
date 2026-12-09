#include "world/level/levelgen/structure/ComponentVillageField2.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentVillageField2::pieceClassTag = 0;

ComponentVillageField2::ComponentVillageField2(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentVillage(i), averageGroundLevel(-1)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentVillageField2::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    (void)structurecomponent;
    (void)list;
    (void)random;
}

ComponentVillageField2* ComponentVillageField2::func_35089_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, 0, 0, 0, 7, 4, 9, l);
    if (!canVillageGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentVillageField2(i1, random, structureboundingbox, l);
    }
}

bool ComponentVillageField2::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    if (averageGroundLevel < 0)
    {
        averageGroundLevel = getAverageGroundLevel(world, structureboundingbox);
        if (averageGroundLevel < 0)
        {
            return true;
        }
        boundingBox.offset(0, ((averageGroundLevel - boundingBox.maxY) + 4) - 1, 0);
    }
    fillWithBlocks(world, structureboundingbox, 0, 1, 0, 6, 4, 8, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 1, 0, 1, 2, 0, 7, Block::tilledField->blockID, Block::tilledField->blockID, false);
    fillWithBlocks(world, structureboundingbox, 4, 0, 1, 5, 0, 7, Block::tilledField->blockID, Block::tilledField->blockID, false);
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 0, 0, 8, Block::wood->blockID, Block::wood->blockID, false);
    fillWithBlocks(world, structureboundingbox, 6, 0, 0, 6, 0, 8, Block::wood->blockID, Block::wood->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 0, 0, 5, 0, 0, Block::wood->blockID, Block::wood->blockID, false);
    fillWithBlocks(world, structureboundingbox, 1, 0, 8, 5, 0, 8, Block::wood->blockID, Block::wood->blockID, false);
    fillWithBlocks(world, structureboundingbox, 3, 0, 1, 3, 0, 7, Block::waterMoving->blockID, Block::waterMoving->blockID, false);
    for (int i = 1; i <= 7; i++)
    {
        placeBlockAtCurrentPosition(world, Block::crops->blockID, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2, 7), 1, 1, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::crops->blockID, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2, 7), 2, 1, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::crops->blockID, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2, 7), 4, 1, i, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::crops->blockID, RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 2, 7), 5, 1, i, structureboundingbox);
    }

    for (int j = 0; j < 9; j++)
    {
        for (int k = 0; k < 7; k++)
        {
            clearCurrentPositionBlocksUpwards(world, k, 4, j, structureboundingbox);
            fillCurrentPositionBlocksDownwards(world, Block::dirt->blockID, 0, k, -1, j, structureboundingbox);
        }
    }

    return true;
}

} // namespace RevisionEngine
