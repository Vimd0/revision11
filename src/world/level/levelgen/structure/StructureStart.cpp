#include "world/level/levelgen/structure/StructureStart.h"

#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureStart::StructureStart() : components(), boundingBox()
{
}

StructureStart::~StructureStart()
{
}

StructureBoundingBox StructureStart::getBoundingBox() const
{
    return boundingBox;
}

std::vector<StructureComponent*>& StructureStart::func_40560_b()
{
    return components;
}

void StructureStart::generateStructure(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    for (auto iterator = components.begin(); iterator != components.end();)
    {
        StructureComponent* structurecomponent = *iterator;
        if (structurecomponent->getBoundingBox().intersectsWith(structureboundingbox) && !structurecomponent->addComponentParts(world, random, structureboundingbox))
        {
            iterator = components.erase(iterator);
        }
        else
        {
            ++iterator;
        }
    }
}

void StructureStart::updateBoundingBox()
{
    boundingBox = StructureBoundingBox::getNewBoundingBox();
    for (auto& structurecomponent : components)
    {
        boundingBox.resizeBoundingBoxTo(structurecomponent->getBoundingBox());
    }
}

void StructureStart::markAvailableHeight(World* world, RevisionEngine::util::Random& random, int i)
{
    int j = world->seaLevel - i;
    int k = boundingBox.getYSize() + 1;
    if (k < j)
    {
        k += random.nextInt(j - k);
    }
    int l = k - boundingBox.maxY;
    boundingBox.offset(0, l, 0);
    for (auto& structurecomponent : components)
    {
        structurecomponent->getBoundingBox().offset(0, l, 0);
    }
}

void StructureStart::func_40559_a(World* world, RevisionEngine::util::Random& random, int i, int j)
{
    (void)world;
    int k = ((j - i) + 1) - boundingBox.getYSize();
    int l = 1;
    if (k > 1)
    {
        l = i + random.nextInt(k);
    }
    else
    {
        l = i;
    }
    int i1 = l - boundingBox.minY;
    boundingBox.offset(0, i1, 0);
    for (auto& structurecomponent : components)
    {
        structurecomponent->getBoundingBox().offset(0, i1, 0);
    }
}

void StructureStart::clipToWorldBounds(World* world)
{
    if (world == nullptr || !world->isFiniteWorld())
    {
        return;
    }
    const int minBlock = world->getWorldMinBlock() + 1;
    const int maxBlock = world->getWorldMaxBlock() - 1;
    for (auto iterator = components.begin(); iterator != components.end();)
    {
        const StructureBoundingBox& boundingbox = (*iterator)->getBoundingBox();
        if (boundingbox.minX <= minBlock || boundingbox.minZ <= minBlock || boundingbox.maxX >= maxBlock || boundingbox.maxZ >= maxBlock)
        {
            iterator = components.erase(iterator);
        }
        else
        {
            ++iterator;
        }
    }
    updateBoundingBox();
}

bool StructureStart::isSizeableStructure()
{
    return !components.empty();
}

} // namespace RevisionEngine
