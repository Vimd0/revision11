#pragma once

#include "world/item/Item.h"
#include "world/item/EnumArmorMaterial.h"

#include <array>

namespace RevisionEngine
{

// Wearable armor that reduces damage and loses durability.
class ItemArmor : public Item
{
public:
    ItemArmor(int i, EnumArmorMaterial enumarmormaterial, int j, int k);

    int getItemEnchantability() override;

    static int func_94602_b(int armorType);

    const int armorType;
    const int damageReduceAmount;
    const int renderIndex;

private:
    static const std::array<int, 4> maxDamageArray;
    const EnumArmorMaterial material;
};

} // namespace RevisionEngine
