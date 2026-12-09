#pragma once

#include "util/weighted/WeightedRandomChoice.h"

#include <vector>

namespace RevisionEngine
{

class IInventory;
class ItemStack;

namespace util
{
class Random;
}

// Chest loot entry with an item, stack range and weight.
class WeightedRandomChestContent : public WeightedRandomChoice
{
public:
    // (id, metadata, min, max, weight)
    WeightedRandomChestContent(int itemId, int itemMetadata, int minimum, int maximum, int weight);

    ItemStack* getItemStack() const
    {
        return theItemId;
    }

    int getMinimumChance() const
    {
        return theMinimumChanceToGenerateItem;
    }

    int getMaximumChance() const
    {
        return theMaximumChanceToGenerateItem;
    }

    // Fills a chest inventory with `count` weighted random picks.
    static void generateChestContents(util::Random& random, const std::vector<WeightedRandomChestContent*>& content, IInventory* inventory, int count);

private:
    ItemStack* theItemId;
    int theMinimumChanceToGenerateItem;
    int theMaximumChanceToGenerateItem;
};

} // namespace RevisionEngine
