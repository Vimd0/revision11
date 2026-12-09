#pragma once

#include "util/Random.h"

namespace RevisionEngine
{

// Chooses block IDs for randomized structure fills.
class StructurePieceBlockSelector
{
public:
    int selectedBlockId = 0;
    int selectedBlockMetaData = 0;

    StructurePieceBlockSelector()
    {
    }

    virtual ~StructurePieceBlockSelector()
    {
    }

    virtual void selectBlocks(RevisionEngine::util::Random& random, int i, int j, int k, bool flag) = 0;

    int getSelectedBlockId() const
    {
        return selectedBlockId;
    }

    int getSelectedBlockMetaData() const
    {
        return selectedBlockMetaData;
    }
};

} // namespace RevisionEngine
