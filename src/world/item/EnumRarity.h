#pragma once

namespace RevisionEngine
{

enum class EnumRarity
{
    common,
    uncommon,
    rare,
    epic,
    Count
};

inline const char* enumRarityName(EnumRarity rarity)
{
    switch (rarity)
    {
        case EnumRarity::common:
            return "common";
        case EnumRarity::uncommon:
            return "uncommon";
        case EnumRarity::rare:
            return "rare";
        case EnumRarity::epic:
            return "epic";
        case EnumRarity::Count:
            break;
    }
    return "";
}

inline int enumRarityColor(EnumRarity rarity)
{
    switch (rarity)
    {
        case EnumRarity::common:
            return 15;
        case EnumRarity::uncommon:
            return 14;
        case EnumRarity::rare:
            return 11;
        case EnumRarity::epic:
            return 13;
        case EnumRarity::Count:
            break;
    }
    return 0;
}

inline const char* enumRarityLabel(EnumRarity rarity)
{
    switch (rarity)
    {
        case EnumRarity::common:
            return "Common";
        case EnumRarity::uncommon:
            return "Uncommon";
        case EnumRarity::rare:
            return "Rare";
        case EnumRarity::epic:
            return "Epic";
        case EnumRarity::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
