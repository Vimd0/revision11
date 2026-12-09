#include "util/weighted/WeightedRandomChestContent.h"

#include "util/weighted/WeightedRandom.h"
#include "world/inventory/IInventory.h"
#include "world/item/ItemStack.h"
#include "util/Random.h"

namespace RevisionEngine
{

WeightedRandomChestContent::WeightedRandomChestContent(int itemId, int itemMetadata, int minimum, int maximum, int weight) : WeightedRandomChoice(weight), theItemId(new ItemStack(itemId, 1, itemMetadata)), theMinimumChanceToGenerateItem(minimum), theMaximumChanceToGenerateItem(maximum)
{
}

void WeightedRandomChestContent::generateChestContents(util::Random& random, const std::vector<WeightedRandomChestContent*>& content, IInventory* inventory, int count)
{
    if (inventory == nullptr)
    {
        return;
    }
    std::vector<WeightedRandomChoice*> choices(content.begin(), content.end());
    for (int i = 0; i < count; i++)
    {
        auto* entry = static_cast<WeightedRandomChestContent*>(WeightedRandom::chooseOne(random, choices));
        if (entry == nullptr)
        {
            continue;
        }
        const int amount = entry->theMinimumChanceToGenerateItem
            + random.nextInt(entry->theMaximumChanceToGenerateItem - entry->theMinimumChanceToGenerateItem + 1);
        if (entry->theItemId->getMaxStackSize() >= amount)
        {
            ItemStack* stack = entry->theItemId->copy();
            stack->stackSize = amount;
            inventory->setInventorySlotContents(random.nextInt(inventory->getSizeInventory()), stack);
        }
        else
        {
            for (int j = 0; j < amount; j++)
            {
                ItemStack* stack = entry->theItemId->copy();
                stack->stackSize = 1;
                inventory->setInventorySlotContents(random.nextInt(inventory->getSizeInventory()), stack);
            }
        }
    }
}

} // namespace RevisionEngine
