#pragma once

namespace RevisionEngine
{

enum class EnumToolMaterial
{
    Wood,
    Stone,
    Iron,
    Emerald,
    Gold,
    Count
};

// Values for a tool material: harvest level, durability, speed and damage.
struct EnumToolMaterialInfo
{
    int harvestLevel;
    int maxUses;
    float efficiencyOnProperMaterial;
    int damageVsEntity;
    int enchantability;
};

inline constexpr EnumToolMaterialInfo enumToolMaterialInfo[static_cast<int>(EnumToolMaterial::Count)] = {
    {0, 59, 2.0f, 0, 15},    // Wood
    {1, 131, 4.0f, 1, 5},    // Stone
    {2, 250, 6.0f, 2, 14},   // Iron
    {3, 1561, 8.0f, 3, 10},  // Emerald
    {0, 32, 12.0f, 0, 22}    // Gold
};

inline const char* enumToolMaterialName(EnumToolMaterial material)
{
    switch (material)
    {
        case EnumToolMaterial::Wood:
            return "WOOD";
        case EnumToolMaterial::Stone:
            return "STONE";
        case EnumToolMaterial::Iron:
            return "IRON";
        case EnumToolMaterial::Emerald:
            return "EMERALD";
        case EnumToolMaterial::Gold:
            return "GOLD";
        case EnumToolMaterial::Count:
            break;
    }
    return "";
}

inline int enumToolMaterialMaxUses(EnumToolMaterial material)
{
    return enumToolMaterialInfo[static_cast<int>(material)].maxUses;
}

inline float enumToolMaterialEfficiencyOnProperMaterial(EnumToolMaterial material)
{
    return enumToolMaterialInfo[static_cast<int>(material)].efficiencyOnProperMaterial;
}

inline int enumToolMaterialDamageVsEntity(EnumToolMaterial material)
{
    return enumToolMaterialInfo[static_cast<int>(material)].damageVsEntity;
}

inline int enumToolMaterialHarvestLevel(EnumToolMaterial material)
{
    return enumToolMaterialInfo[static_cast<int>(material)].harvestLevel;
}

inline int enumToolMaterialEnchantability(EnumToolMaterial material)
{
    return enumToolMaterialInfo[static_cast<int>(material)].enchantability;
}

} // namespace RevisionEngine
