#pragma once

#include <map>

namespace RevisionEngine
{

class ItemStack;

// Smelting recipes and their experience rewards.
class FurnaceRecipes
{
public:
    static FurnaceRecipes* smelting();

    void addSmelting(int i, ItemStack* itemstack, float f);
    ItemStack* getSmeltingResult(int i);
    std::map<int, ItemStack*>& getSmeltingList();
    float getExperience(int i);

private:
    FurnaceRecipes();

    std::map<int, ItemStack*> smeltingList;
    std::map<int, float> experienceList;
};

} // namespace RevisionEngine
