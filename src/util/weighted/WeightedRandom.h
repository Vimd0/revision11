#pragma once

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class WeightedRandomChoice;

// Picks one entry from a list by item weight.
class WeightedRandom
{
public:
    static int func_35736_a(const std::vector<WeightedRandomChoice*>& collection);
    static WeightedRandomChoice* func_35734_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& collection, int i);
    static WeightedRandomChoice* func_35733_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& collection);
    static int sumWeights(const std::vector<WeightedRandomChoice*>& aweightedrandomchoice);
    static WeightedRandomChoice* func_35732_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& aweightedrandomchoice, int i);
    static WeightedRandomChoice* chooseOne(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& aweightedrandomchoice);
};

} // namespace RevisionEngine
