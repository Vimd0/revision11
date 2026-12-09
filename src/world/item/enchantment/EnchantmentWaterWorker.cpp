#include "world/item/enchantment/EnchantmentWaterWorker.h"

namespace RevisionEngine
{

EnchantmentWaterWorker::EnchantmentWaterWorker(int i, int j) : Enchantment(i, j, EnumEnchantmentType::armor_head)
{
    setName("waterWorker");
}

int EnchantmentWaterWorker::getMinEnchantability(int) const
{
    return 1;
}

int EnchantmentWaterWorker::getMaxEnchantability(int i) const
{
    return getMinEnchantability(i) + 40;
}

int EnchantmentWaterWorker::getMaxLevel() const
{
    return 1;
}

} // namespace RevisionEngine
