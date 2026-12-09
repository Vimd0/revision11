#include "world/level/levelgen/structure/ComponentMineshaftCross.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureMineshaftPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentMineshaftCross::ComponentMineshaftCross(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : StructureComponent(i), field_35073_a(j), field_35072_b(structureboundingbox.getYSize() > 3)
{
    (void)random;
    boundingBox = structureboundingbox;
}

StructureBoundingBox* ComponentMineshaftCross::func_35071_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox(i, j, k, i, j + 2, k);
    if (random.nextInt(4) == 0)
    {
        structureboundingbox.maxY += 4;
    }
    switch (l)
    {
        case 2:
            structureboundingbox.minX = i - 1;
            structureboundingbox.maxX = i + 3;
            structureboundingbox.minZ = k - 4;
            break;

        case 0:
            structureboundingbox.minX = i - 1;
            structureboundingbox.maxX = i + 3;
            structureboundingbox.maxZ = k + 4;
            break;

        case 1:
            structureboundingbox.minX = i - 4;
            structureboundingbox.minZ = k - 1;
            structureboundingbox.maxZ = k + 3;
            break;

        case 3:
            structureboundingbox.maxX = i + 4;
            structureboundingbox.minZ = k - 1;
            structureboundingbox.maxZ = k + 3;
            break;
    }
    if (StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new StructureBoundingBox(structureboundingbox);
    }
}

void ComponentMineshaftCross::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    int i = getComponentType();
    switch (field_35073_a)
    {
        case 2:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ - 1, 2, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.minZ + 1, 1, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.minZ + 1, 3, i);
            break;

        case 0:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.maxZ + 1, 0, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.minZ + 1, 1, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.minZ + 1, 3, i);
            break;

        case 1:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ - 1, 2, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.maxZ + 1, 0, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.minZ + 1, 1, i);
            break;

        case 3:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ - 1, 2, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY, boundingBox.maxZ + 1, 0, i);
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.minZ + 1, 3, i);
            break;
    }
    if (field_35072_b)
    {
        if (random.nextBoolean())
        {
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY + 3 + 1, boundingBox.minZ - 1, 2, i);
        }
        if (random.nextBoolean())
        {
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY + 3 + 1, boundingBox.minZ + 1, 1, i);
        }
        if (random.nextBoolean())
        {
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY + 3 + 1, boundingBox.minZ + 1, 3, i);
        }
        if (random.nextBoolean())
        {
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + 1, boundingBox.minY + 3 + 1, boundingBox.maxZ + 1, 0, i);
        }
    }
}

bool ComponentMineshaftCross::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    if (field_35072_b)
    {
        fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ, boundingBox.maxX - 1, (boundingBox.minY + 3) - 1, boundingBox.maxZ, 0, 0, false);
        fillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.minY, boundingBox.minZ + 1, boundingBox.maxX, (boundingBox.minY + 3) - 1, boundingBox.maxZ - 1, 0, 0, false);
        fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.maxY - 2, boundingBox.minZ, boundingBox.maxX - 1, boundingBox.maxY, boundingBox.maxZ, 0, 0, false);
        fillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.maxY - 2, boundingBox.minZ + 1, boundingBox.maxX, boundingBox.maxY, boundingBox.maxZ - 1, 0, 0, false);
        fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.minY + 3, boundingBox.minZ + 1, boundingBox.maxX - 1, boundingBox.minY + 3, boundingBox.maxZ - 1, 0, 0, false);
    }
    else
    {
        fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ, boundingBox.maxX - 1, boundingBox.maxY, boundingBox.maxZ, 0, 0, false);
        fillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.minY, boundingBox.minZ + 1, boundingBox.maxX, boundingBox.maxY, boundingBox.maxZ - 1, 0, 0, false);
    }
    fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.minY, boundingBox.minZ + 1, boundingBox.minX + 1, boundingBox.maxY, boundingBox.minZ + 1, Block::planks->blockID, 0, false);
    fillWithBlocks(world, structureboundingbox, boundingBox.minX + 1, boundingBox.minY, boundingBox.maxZ - 1, boundingBox.minX + 1, boundingBox.maxY, boundingBox.maxZ - 1, Block::planks->blockID, 0, false);
    fillWithBlocks(world, structureboundingbox, boundingBox.maxX - 1, boundingBox.minY, boundingBox.minZ + 1, boundingBox.maxX - 1, boundingBox.maxY, boundingBox.minZ + 1, Block::planks->blockID, 0, false);
    fillWithBlocks(world, structureboundingbox, boundingBox.maxX - 1, boundingBox.minY, boundingBox.maxZ - 1, boundingBox.maxX - 1, boundingBox.maxY, boundingBox.maxZ - 1, Block::planks->blockID, 0, false);
    return true;
}

} // namespace RevisionEngine
