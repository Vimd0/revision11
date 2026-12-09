#pragma once

namespace RevisionEngine
{

class WeightedRandomChoice
{
public:
    int itemWeight;

    explicit WeightedRandomChoice(int i) : itemWeight(i)
    {
    }
};

} // namespace RevisionEngine
