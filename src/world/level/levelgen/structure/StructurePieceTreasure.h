#pragma once

#include "util/weighted/WeightedRandomChoice.h"

namespace RevisionEngine
{

// Weighted loot entry for a structure chest.
class StructurePieceTreasure : public WeightedRandomChoice
{
public:
    int itemID;
    int itemMetadata;
    int minItemStack;
    int maxItemStack;

    StructurePieceTreasure(int i, int j, int k, int l, int i1) : WeightedRandomChoice(i1), itemID(i), itemMetadata(j), minItemStack(k), maxItemStack(l)
    {
    }
};

} // namespace RevisionEngine
