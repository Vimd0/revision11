#pragma once

#include <map>

namespace RevisionEngine
{

class ItemStack;

class FurnaceRecipes
{
public:
    static FurnaceRecipes* smelting();

    void addSmelting(int i, ItemStack* itemstack);
    ItemStack* getSmeltingResult(int i);
    std::map<int, ItemStack*>& getSmeltingList();

private:
    FurnaceRecipes();

    std::map<int, ItemStack*> smeltingList;
};

} // namespace RevisionEngine
