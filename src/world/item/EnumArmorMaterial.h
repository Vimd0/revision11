#pragma once

namespace RevisionEngine
{

enum class EnumArmorMaterial
{
    Cloth,
    Chain,
    Iron,
    Gold,
    Diamond,
    Count
};

// Values for an armor material: durability, defense and enchantability.
struct EnumArmorMaterialInfo
{
    int maxDamageFactor;
    int damageReductionAmount[4];
    int enchantability;
};

inline constexpr EnumArmorMaterialInfo enumArmorMaterialInfo[static_cast<int>(EnumArmorMaterial::Count)] = {
    {5, {1, 3, 2, 1}, 15},   // Cloth
    {15, {2, 5, 4, 1}, 12},  // Chain
    {15, {2, 6, 5, 2}, 9},   // Iron
    {7, {2, 5, 3, 1}, 25},   // Gold
    {33, {3, 8, 6, 3}, 10}   // Diamond
};

inline constexpr int itemArmorMaxDamageArray(int slot)
{
    constexpr int maxDamageArray[4] = {11, 16, 15, 13};
    return maxDamageArray[slot];
}

inline const char* enumArmorMaterialName(EnumArmorMaterial material)
{
    switch (material)
    {
        case EnumArmorMaterial::Cloth:
            return "CLOTH";
        case EnumArmorMaterial::Chain:
            return "CHAIN";
        case EnumArmorMaterial::Iron:
            return "IRON";
        case EnumArmorMaterial::Gold:
            return "GOLD";
        case EnumArmorMaterial::Diamond:
            return "DIAMOND";
        case EnumArmorMaterial::Count:
            break;
    }
    return "";
}

inline int func_40576_a(EnumArmorMaterial material, int slot)
{
    return itemArmorMaxDamageArray(slot) * enumArmorMaterialInfo[static_cast<int>(material)].maxDamageFactor;
}

inline int enumArmorMaterialDamageReductionAmount(EnumArmorMaterial material, int slot)
{
    return enumArmorMaterialInfo[static_cast<int>(material)].damageReductionAmount[slot];
}

inline int enumArmorMaterialEnchantability(EnumArmorMaterial material)
{
    return enumArmorMaterialInfo[static_cast<int>(material)].enchantability;
}

} // namespace RevisionEngine
