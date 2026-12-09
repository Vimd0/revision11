#pragma once

namespace RevisionEngine
{

class Item;

enum class EnumEnchantmentType
{
    all,
    armor,
    armor_feet,
    armor_legs,
    armor_torso,
    armor_head,
    weapon,
    digger,
    bow,
    Count
};

inline const char* enumEnchantmentTypeName(EnumEnchantmentType type)
{
    switch (type)
    {
        case EnumEnchantmentType::all:
            return "all";
        case EnumEnchantmentType::armor:
            return "armor";
        case EnumEnchantmentType::armor_feet:
            return "armor_feet";
        case EnumEnchantmentType::armor_legs:
            return "armor_legs";
        case EnumEnchantmentType::armor_torso:
            return "armor_torso";
        case EnumEnchantmentType::armor_head:
            return "armor_head";
        case EnumEnchantmentType::weapon:
            return "weapon";
        case EnumEnchantmentType::digger:
            return "digger";
        case EnumEnchantmentType::bow:
            return "bow";
        case EnumEnchantmentType::Count:
            break;
    }
    return "";
}

// Java's EnumEnchantmentType.canEnchantItem(Item).
// Defined in EnumEnchantmentType.cpp (needs complete Item subclass types for the instanceof checks).
bool enumEnchantmentTypeCanEnchantItem(EnumEnchantmentType type, const Item& item);

} // namespace RevisionEngine
