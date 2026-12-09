#include "world/item/ItemArmor.h"

namespace RevisionEngine
{

const std::array<int, 4> ItemArmor::maxDamageArray = {11, 16, 15, 13};

ItemArmor::ItemArmor(int i, EnumArmorMaterial enumarmormaterial, int j, int k) : Item(i), armorType(k), renderIndex(j), damageReduceAmount(enumArmorMaterialDamageReductionAmount(enumarmormaterial, k)), material(enumarmormaterial)
{
    setMaxDamage(func_40576_a(enumarmormaterial, k));
    maxStackSize = 1;
}

int ItemArmor::getItemEnchantability()
{
    return enumArmorMaterialEnchantability(material);
}

const std::array<int, 4>& ItemArmor::getMaxDamageArray()
{
    return maxDamageArray;
}

int ItemArmor::func_94602_b(int armorType)
{
    switch (armorType)
    {
        case 0:
        case 1:
        case 2:
        case 3:
            return 15 + armorType * 16;
        default:
            return -1;
    }
}

} // namespace RevisionEngine
