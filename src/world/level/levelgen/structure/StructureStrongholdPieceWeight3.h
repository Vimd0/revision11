#pragma once

#include "world/level/levelgen/structure/StructureStrongholdPieceWeight.h"

namespace RevisionEngine
{

// Stronghold piece weight that needs six earlier rooms.
class StructureStrongholdPieceWeight3 : public StructureStrongholdPieceWeight
{
public:
    StructureStrongholdPieceWeight3(const void* class1, int i, int j) : StructureStrongholdPieceWeight(class1, i, j)
    {
    }

    bool canSpawnMoreStructuresOfType(int i) const override {return StructureStrongholdPieceWeight::canSpawnMoreStructuresOfType(i) && i > 5;
    }
};

} // namespace RevisionEngine
