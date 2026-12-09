#pragma once

#include "world/level/levelgen/structure/StructurePieceBlockSelector.h"

namespace RevisionEngine
{

class StructureStrongholdPieceWeight2;

// Chooses stronghold stone and brick variants.
class StructureStrongholdStones : public StructurePieceBlockSelector
{
public:
    StructureStrongholdStones(StructureStrongholdPieceWeight2* structurestrongholdpieceweight2);

    void selectBlocks(RevisionEngine::util::Random& random, int i, int j, int k, bool flag) override;

private:
    StructureStrongholdStones();
};

} // namespace RevisionEngine

