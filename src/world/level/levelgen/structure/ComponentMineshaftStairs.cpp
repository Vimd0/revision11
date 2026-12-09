#include "world/level/levelgen/structure/ComponentMineshaftStairs.h"

#include "world/level/levelgen/structure/StructureMineshaftPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentMineshaftStairs::ComponentMineshaftStairs(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : StructureComponent(i)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

StructureBoundingBox* ComponentMineshaftStairs::func_35027_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    (void)random;
    StructureBoundingBox structureboundingbox = StructureBoundingBox(i, j - 5, k, i, j + 2, k);
    switch (l)
    {
        case 2:
            structureboundingbox.maxX = i + 2;
            structureboundingbox.minZ = k - 8;
            break;

        case 0:
            structureboundingbox.maxX = i + 2;
            structureboundingbox.maxZ = k + 8;
            break;

        case 1:
            structureboundingbox.minX = i - 8;
            structureboundingbox.maxZ = k + 2;
            break;

        case 3:
            structureboundingbox.maxX = i + 8;
            structureboundingbox.maxZ = k + 2;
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

void ComponentMineshaftStairs::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    int i = getComponentType();
    switch (coordBaseMode)
    {
        case 2:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX, boundingBox.minY, boundingBox.minZ - 1, 2, i);
            break;

        case 0:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX, boundingBox.minY, boundingBox.maxZ + 1, 0, i);
            break;

        case 1:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.minZ, 1, i);
            break;

        case 3:
            StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.minZ, 3, i);
            break;
    }
}

bool ComponentMineshaftStairs::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithBlocks(world, structureboundingbox, 0, 5, 0, 2, 7, 1, 0, 0, false);
    fillWithBlocks(world, structureboundingbox, 0, 0, 7, 2, 2, 8, 0, 0, false);
    for (int i = 0; i < 5; i++)
    {
        fillWithBlocks(world, structureboundingbox, 0, 5 - i - (i >= 4 ? 0 : 1), 2 + i, 2, 7 - i, 2 + i, 0, 0, false);
    }

    return true;
}

} // namespace RevisionEngine
