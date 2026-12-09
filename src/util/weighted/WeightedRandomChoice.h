#pragma once

namespace RevisionEngine
{

// Base choice that carries a selection weight.
class WeightedRandomChoice
{
public:
    int itemWeight;

    explicit WeightedRandomChoice(int i) : itemWeight(i)
    {
    }
};

} // namespace RevisionEngine
