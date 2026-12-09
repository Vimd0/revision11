#include "util/weighted/WeightedRandom.h"

#include <stdexcept>

#include "util/weighted/WeightedRandomChoice.h"
#include "util/Random.h"

namespace RevisionEngine
{

int WeightedRandom::func_35736_a(const std::vector<WeightedRandomChoice*>& collection)
{
    int i = 0;
    for (auto it = collection.begin(); it != collection.end(); ++it)
    {
        WeightedRandomChoice* weightedrandomchoice = *it;
        i += weightedrandomchoice->itemWeight;
    }
    return i;
}

WeightedRandomChoice* WeightedRandom::func_35734_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& collection, int i)
{
    if (i <= 0)
    {
        throw std::invalid_argument("");
    }
    int j = random.nextInt(i);
    for (auto it = collection.begin(); it != collection.end(); ++it)
    {
        WeightedRandomChoice* weightedrandomchoice = *it;
        j -= weightedrandomchoice->itemWeight;
        if (j < 0)
        {
            return weightedrandomchoice;
        }
    }
    return nullptr;
}

WeightedRandomChoice* WeightedRandom::func_35733_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& collection)
{
    return func_35734_a(random, collection, func_35736_a(collection));
}

int WeightedRandom::sumWeights(const std::vector<WeightedRandomChoice*>& aweightedrandomchoice)
{
    int i = 0;
    for (auto it = aweightedrandomchoice.begin(); it != aweightedrandomchoice.end(); ++it)
    {
        WeightedRandomChoice* weightedrandomchoice = *it;
        i += weightedrandomchoice->itemWeight;
    }
    return i;
}

WeightedRandomChoice* WeightedRandom::func_35732_a(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& aweightedrandomchoice, int i)
{
    if (i <= 0)
    {
        throw std::invalid_argument("");
    }
    int j = random.nextInt(i);
    for (auto it = aweightedrandomchoice.begin(); it != aweightedrandomchoice.end(); ++it)
    {
        WeightedRandomChoice* weightedrandomchoice = *it;
        j -= weightedrandomchoice->itemWeight;
        if (j < 0)
        {
            return weightedrandomchoice;
        }
    }
    return nullptr;
}

WeightedRandomChoice* WeightedRandom::chooseOne(RevisionEngine::util::Random& random, const std::vector<WeightedRandomChoice*>& aweightedrandomchoice)
{
    return func_35732_a(random, aweightedrandomchoice, sumWeights(aweightedrandomchoice));
}

} // namespace RevisionEngine
