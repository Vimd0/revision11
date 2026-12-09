#pragma once

#include "world/item/ItemStack.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class Block;
class Item;

// Recipe ingredient: item, metadata and count.
class RecipeObject
{
public:
    enum class Kind { Row, Rows, Mapping, Stack };

    Kind kind;
    std::string row;
    std::vector<std::string> rows;
    char symbol;
    ItemStack* stack;

    explicit RecipeObject(const std::string& s): kind(Kind::Row), row(s), symbol(0), stack(nullptr)
    {
    }

    explicit RecipeObject(const std::vector<std::string>& s): kind(Kind::Rows), rows(s), symbol(0), stack(nullptr)
    {
    }

    // Shaped mapping: Block ingredients become ItemStack(block, 1, -1) so any
    // damage matches; Item ingredients become ItemStack(item) (damage 0).
    RecipeObject(char c, Item* item): kind(Kind::Mapping), symbol(c), stack(new ItemStack(item))
    {
    }

    RecipeObject(char c, Block* block): kind(Kind::Mapping), symbol(c), stack(new ItemStack(block, 1, -1))
    {
    }

    RecipeObject(char c, ItemStack* itemstack): kind(Kind::Mapping), symbol(c), stack(itemstack)
    {
    }

    // Shapeless entries: Block and Item both become damage-0 stacks.
    explicit RecipeObject(Item* item): kind(Kind::Stack), symbol(0), stack(new ItemStack(item))
    {
    }

    explicit RecipeObject(Block* block): kind(Kind::Stack), symbol(0), stack(new ItemStack(block))
    {
    }

    explicit RecipeObject(ItemStack* itemstack): kind(Kind::Stack), symbol(0), stack(itemstack->copy()){
    }
};

} // namespace RevisionEngine
