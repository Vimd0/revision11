#pragma once

#include "util/Random.h"

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace RevisionEngine::util
{

// Base choice that carries a selection weight.
struct WeightedRandomChoice
{
    int itemWeight;

    explicit WeightedRandomChoice(int weight) : itemWeight(weight)
    {
    }
};

template <typename Choice>
int sumWeights(const std::vector<Choice*>& choices)
{
    int total = 0;
    for (const Choice* choice : choices)
    {
        total += choice->itemWeight;
    }
    return total;
}

template <typename Choice>
Choice* getRandomItem(Random& random, const std::vector<Choice*>& choices, int totalWeight)
{
    if (totalWeight <= 0)
    {
        throw std::invalid_argument("totalWeight must be positive");
    }
    int n = random.nextInt(totalWeight);
    for (Choice* choice : choices)
    {
        n -= choice->itemWeight;
        if (n < 0)
        {
            return choice;
        }
    }
    return nullptr;
}

template <typename Choice>
Choice* getRandomItem(Random& random, const std::vector<Choice*>& choices)
{
    return getRandomItem(random, choices, sumWeights(choices));
}

template <typename Choice, std::size_t N>
int sumWeights(const Choice* const (&choices)[N])
{
    int total = 0;
    for (std::size_t i = 0; i < N; i++)
    {
        total += choices[i]->itemWeight;
    }
    return total;
}

template <typename Choice, std::size_t N>
Choice* getRandomItem(Random& random, const Choice* const (&choices)[N], int totalWeight)
{
    if (totalWeight <= 0)
    {
        throw std::invalid_argument("totalWeight must be positive");
    }
    int n = random.nextInt(totalWeight);
    for (std::size_t i = 0; i < N; i++)
    {
        Choice* choice = choices[i];
        n -= choice->itemWeight;
        if (n < 0)
        {
            return choice;
        }
    }
    return nullptr;
}

template <typename Choice, std::size_t N>
Choice* chooseOne(Random& random, const Choice* const (&choices)[N])
{
    return getRandomItem(random, choices, sumWeights(choices));
}

} // namespace RevisionEngine::util
