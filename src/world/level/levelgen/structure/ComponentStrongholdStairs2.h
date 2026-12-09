#pragma once

#include "world/level/levelgen/structure/ComponentStrongholdStairs.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/levelgen/structure/StructureStrongholdPieceWeight.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentStrongholdPortalRoom;
class StructureComponent;

// Stair piece that starts a stronghold.
class ComponentStrongholdStairs2 : public ComponentStrongholdStairs
{
public:
    StructureStrongholdPieceWeight* field_35038_a;
    ComponentStrongholdPortalRoom* field_40009_b;
    std::vector<StructureComponent*> field_35037_b;

    ComponentStrongholdStairs2(int i, RevisionEngine::util::Random& random, int j, int k);

    ChunkPosition func_40008_a_() const override;
};

} // namespace RevisionEngine

