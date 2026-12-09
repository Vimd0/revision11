#include "world/level/levelgen/structure/ComponentVillageTorch.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentVillageTorch::ComponentVillageTorch(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentVillage(i), averageGroundLevel(-1)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentVillageTorch::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    (void)structurecomponent;
    (void)list;
    (void)random;
}

StructureBoundingBox* ComponentVillageTorch::func_35099_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    (void)random;
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, 0, 0, 0, 3, 4, 2, l);
    if (StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new StructureBoundingBox(structureboundingbox);
    }
}

bool ComponentVillageTorch::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    (void)random;
    if (averageGroundLevel < 0)
    {
        averageGroundLevel = getAverageGroundLevel(world, structureboundingbox);
        if (averageGroundLevel < 0)
        {
            return true;
        }
        boundingBox.offset(0, ((averageGroundLevel - boundingBox.maxY) + 4) - 1, 0);
    }
    fillWithBlocks(world, structureboundingbox, 0, 0, 0, 2, 3, 1, 0, 0, false);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 0, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 1, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::fence->blockID, 0, 1, 2, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::cloth->blockID, 15, 1, 3, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::torchWood->blockID, 15, 0, 3, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::torchWood->blockID, 15, 1, 3, 1, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::torchWood->blockID, 15, 2, 3, 0, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::torchWood->blockID, 15, 1, 3, -1, structureboundingbox);
    return true;
}

} // namespace RevisionEngine
