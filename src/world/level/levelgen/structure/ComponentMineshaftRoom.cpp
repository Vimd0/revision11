#include "world/level/levelgen/structure/ComponentMineshaftRoom.h"

#include <algorithm>

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureMineshaftPieces.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentMineshaftRoom::ComponentMineshaftRoom(int i, RevisionEngine::util::Random& random, int j, int k) : StructureComponent(i)
{
    int maxX = j + 7 + random.nextInt(6);
    int maxY = 54 + random.nextInt(6);
    int maxZ = k + 7 + random.nextInt(6);
    boundingBox = StructureBoundingBox(j, 50, k, maxX, maxY, maxZ);
}

void ComponentMineshaftRoom::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    int i = getComponentType();
    int j1 = boundingBox.getYSize() - 3 - 1;
    if (j1 <= 0)
    {
        j1 = 1;
    }
    for (int j = 0; j < boundingBox.getXSize(); j += 4)
    {
        j += random.nextInt(boundingBox.getXSize());
        if (j + 3 > boundingBox.getXSize())
        {
            break;
        }
        StructureComponent* structurecomponent1 = StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + j, boundingBox.minY + random.nextInt(j1) + 1, boundingBox.minZ - 1, 2, i);
        if (structurecomponent1 != nullptr)
        {
            StructureBoundingBox structureboundingbox = structurecomponent1->getBoundingBox();
            field_35065_a.push_back(StructureBoundingBox(structureboundingbox.minX, structureboundingbox.minY, boundingBox.minZ, structureboundingbox.maxX, structureboundingbox.maxY, boundingBox.minZ + 1));
        }
    }

    for (int k = 0; k < boundingBox.getXSize(); k += 4)
    {
        k += random.nextInt(boundingBox.getXSize());
        if (k + 3 > boundingBox.getXSize())
        {
            break;
        }
        StructureComponent* structurecomponent2 = StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX + k, boundingBox.minY + random.nextInt(j1) + 1, boundingBox.maxZ + 1, 0, i);
        if (structurecomponent2 != nullptr)
        {
            StructureBoundingBox structureboundingbox1 = structurecomponent2->getBoundingBox();
            field_35065_a.push_back(StructureBoundingBox(structureboundingbox1.minX, structureboundingbox1.minY, boundingBox.maxZ - 1, structureboundingbox1.maxX, structureboundingbox1.maxY, boundingBox.maxZ));
        }
    }

    for (int l = 0; l < boundingBox.getZSize(); l += 4)
    {
        l += random.nextInt(boundingBox.getZSize());
        if (l + 3 > boundingBox.getZSize())
        {
            break;
        }
        StructureComponent* structurecomponent3 = StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.minX - 1, boundingBox.minY + random.nextInt(j1) + 1, boundingBox.minZ + l, 1, i);
        if (structurecomponent3 != nullptr)
        {
            StructureBoundingBox structureboundingbox2 = structurecomponent3->getBoundingBox();
            field_35065_a.push_back(StructureBoundingBox(boundingBox.minX, structureboundingbox2.minY, structureboundingbox2.minZ, boundingBox.minX + 1, structureboundingbox2.maxY, structureboundingbox2.maxZ));
        }
    }

    for (int i1 = 0; i1 < boundingBox.getZSize(); i1 += 4)
    {
        i1 += random.nextInt(boundingBox.getZSize());
        if (i1 + 3 > boundingBox.getZSize())
        {
            break;
        }
        StructureComponent* structurecomponent4 = StructureMineshaftPieces::getNextComponent(structurecomponent, list, random, boundingBox.maxX + 1, boundingBox.minY + random.nextInt(j1) + 1, boundingBox.minZ + i1, 3, i);
        if (structurecomponent4 != nullptr)
        {
            StructureBoundingBox structureboundingbox3 = structurecomponent4->getBoundingBox();
            field_35065_a.push_back(StructureBoundingBox(boundingBox.maxX - 1, structureboundingbox3.minY, structureboundingbox3.minZ, boundingBox.maxX, structureboundingbox3.maxY, structureboundingbox3.maxZ));
        }
    }
}

bool ComponentMineshaftRoom::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (isLiquidInStructureBoundingBox(world, structureboundingbox))
    {
        return false;
    }
    fillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.minY, boundingBox.minZ, boundingBox.maxX, boundingBox.minY, boundingBox.maxZ, Block::dirt->blockID, 0, true);
    fillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.minY + 1, boundingBox.minZ, boundingBox.maxX, std::min(boundingBox.minY + 3, boundingBox.maxY), boundingBox.maxZ, 0, 0, false);
    for (const StructureBoundingBox& structureboundingbox1 : field_35065_a)
    {
        fillWithBlocks(world, structureboundingbox, structureboundingbox1.minX, structureboundingbox1.maxY - 2, structureboundingbox1.minZ, structureboundingbox1.maxX, structureboundingbox1.maxY, structureboundingbox1.maxZ, 0, 0, false);
    }
    randomlyRareFillWithBlocks(world, structureboundingbox, boundingBox.minX, boundingBox.minY + 4, boundingBox.minZ, boundingBox.maxX, boundingBox.maxY, boundingBox.maxZ, 0, false);
    return true;
}

} // namespace RevisionEngine
