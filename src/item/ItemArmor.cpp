#include "item/ItemArmor.h"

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

} // namespace RevisionEngine
