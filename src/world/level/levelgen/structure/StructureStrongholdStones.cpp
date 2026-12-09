#include "world/level/levelgen/structure/StructureStrongholdStones.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/StructureStrongholdPieceWeight.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureStrongholdStones::StructureStrongholdStones()
{
}

StructureStrongholdStones::StructureStrongholdStones(StructureStrongholdPieceWeight2* structurestrongholdpieceweight2) : StructureStrongholdStones()
{
    (void)structurestrongholdpieceweight2;
}

void StructureStrongholdStones::selectBlocks(RevisionEngine::util::Random& random, int i, int j, int k, bool flag)
{
    (void)i;
    (void)j;
    (void)k;
    if (!flag)
    {
        selectedBlockId = 0;
        selectedBlockMetaData = 0;
    }
    else
    {
        selectedBlockId = Block::stoneBrick->blockID;
        float f = random.nextFloat();
        if (f < 0.2f)
        {
            selectedBlockMetaData = 2;
        }
        else if (f < 0.5f)
        {
            selectedBlockMetaData = 1;
        }
        else if (f < 0.55f)
        {
            selectedBlockId = Block::silverfish->blockID;
            selectedBlockMetaData = 2;
        }
        else
        {
            selectedBlockMetaData = 0;
        }
    }
}

} // namespace RevisionEngine
