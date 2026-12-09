#pragma once

#include "util/weighted/WeightedRandomChoice.h"

namespace RevisionEngine
{

// Mob spawn entry with class, weight and group size.
class SpawnListEntry : public WeightedRandomChoice
{
public:
    const void* entityClass;
    int field_35591_b;
    int field_35592_c;

    SpawnListEntry(const void* class1, int i, int j, int k) : WeightedRandomChoice(i), entityClass(class1), field_35591_b(j), field_35592_c(k)
    {
    }
};

} // namespace RevisionEngine
