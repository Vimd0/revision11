#pragma once

#include "world/level/levelgen/structure/StructureBoundingBox.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class StructureComponent;
class World;

// Holds the pieces of one generated structure.
class StructureStart
{
public:
    StructureStart();
    virtual ~StructureStart();

    StructureBoundingBox getBoundingBox() const;
    std::vector<StructureComponent*>& func_40560_b();
    void generateStructure(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox);
    virtual bool isSizeableStructure();

protected:
    std::vector<StructureComponent*> components;
    StructureBoundingBox boundingBox;

    void updateBoundingBox();
    void markAvailableHeight(World* world, RevisionEngine::util::Random& random, int i);
    void func_40559_a(World* world, RevisionEngine::util::Random& random, int i, int j);
};

} // namespace RevisionEngine

