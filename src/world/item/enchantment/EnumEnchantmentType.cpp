#include "world/item/enchantment/EnumEnchantmentType.h"

#include "world/item/Item.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemBow.h"
#include "world/item/ItemSword.h"
#include "world/item/ItemTool.h"

namespace RevisionEngine
{

bool enumEnchantmentTypeCanEnchantItem(EnumEnchantmentType type, const Item& item)
{
    if (type == EnumEnchantmentType::all)
    {
        return true;
    }
    if (dynamic_cast<const ItemArmor*>(&item) != nullptr)
    {
        if (type == EnumEnchantmentType::armor)
        {
            return true;
        }
        const ItemArmor& itemarmor = static_cast<const ItemArmor&>(item);
        if (itemarmor.armorType == 0)
        {
            return type == EnumEnchantmentType::armor_head;
        }
        if (itemarmor.armorType == 2)
        {
            return type == EnumEnchantmentType::armor_legs;
        }
        if (itemarmor.armorType == 1)
        {
            return type == EnumEnchantmentType::armor_torso;
        }
        if (itemarmor.armorType == 3)
        {
            return type == EnumEnchantmentType::armor_feet;
        }
        else
        {
            return false;
        }
    }
    if (dynamic_cast<const ItemSword*>(&item) != nullptr)
    {
        return type == EnumEnchantmentType::weapon;
    }
    if (dynamic_cast<const ItemTool*>(&item) != nullptr)
    {
        return type == EnumEnchantmentType::digger;
    }
    if (dynamic_cast<const ItemBow*>(&item) != nullptr)
    {
        return type == EnumEnchantmentType::bow;
    }
    else
    {
        return false;
    }
}

} // namespace RevisionEngine
