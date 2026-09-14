#pragma once

#include <cstddef>
#include <string>

namespace RevisionEngine
{

enum class EnumArt
{
    Kebab,
    Aztec,
    Alban,
    Aztec2,
    Bomb,
    Plant,
    Wasteland,
    Pool,
    Courbet,
    Sea,
    Sunset,
    Creebet,
    Wanderer,
    Graham,
    Match,
    Bust,
    Stage,
    Void,
    SkullAndRoses,
    Fighters,
    Pointer,
    Pigscene,
    BurningSkull,
    Skeleton,
    DonkeyKong,
    Count
};

inline std::string enumArtTitle(EnumArt art)
{
    switch (art)
    {
        case EnumArt::Kebab:
            return "Kebab";
        case EnumArt::Aztec:
            return "Aztec";
        case EnumArt::Alban:
            return "Alban";
        case EnumArt::Aztec2:
            return "Aztec2";
        case EnumArt::Bomb:
            return "Bomb";
        case EnumArt::Plant:
            return "Plant";
        case EnumArt::Wasteland:
            return "Wasteland";
        case EnumArt::Pool:
            return "Pool";
        case EnumArt::Courbet:
            return "Courbet";
        case EnumArt::Sea:
            return "Sea";
        case EnumArt::Sunset:
            return "Sunset";
        case EnumArt::Creebet:
            return "Creebet";
        case EnumArt::Wanderer:
            return "Wanderer";
        case EnumArt::Graham:
            return "Graham";
        case EnumArt::Match:
            return "Match";
        case EnumArt::Bust:
            return "Bust";
        case EnumArt::Stage:
            return "Stage";
        case EnumArt::Void:
            return "Void";
        case EnumArt::SkullAndRoses:
            return "SkullAndRoses";
        case EnumArt::Fighters:
            return "Fighters";
        case EnumArt::Pointer:
            return "Pointer";
        case EnumArt::Pigscene:
            return "Pigscene";
        case EnumArt::BurningSkull:
            return "BurningSkull";
        case EnumArt::Skeleton:
            return "Skeleton";
        case EnumArt::DonkeyKong:
            return "DonkeyKong";
        case EnumArt::Count:
            break;
    }
    return "";
}

inline int enumArtSizeX(EnumArt art)
{
    switch (art)
    {
        case EnumArt::Kebab:
        case EnumArt::Aztec:
        case EnumArt::Alban:
        case EnumArt::Aztec2:
        case EnumArt::Bomb:
        case EnumArt::Plant:
        case EnumArt::Wasteland:
            return 16;
        case EnumArt::Pool:
        case EnumArt::Courbet:
        case EnumArt::Sea:
        case EnumArt::Sunset:
        case EnumArt::Creebet:
            return 32;
        case EnumArt::Wanderer:
        case EnumArt::Graham:
            return 16;
        case EnumArt::Match:
        case EnumArt::Bust:
        case EnumArt::Stage:
        case EnumArt::Void:
        case EnumArt::SkullAndRoses:
            return 32;
        case EnumArt::Fighters:
            return 64;
        case EnumArt::Pointer:
        case EnumArt::Pigscene:
        case EnumArt::BurningSkull:
            return 64;
        case EnumArt::Skeleton:
        case EnumArt::DonkeyKong:
            return 64;
        case EnumArt::Count:
            break;
    }
    return 0;
}

inline int enumArtSizeY(EnumArt art)
{
    switch (art)
    {
        case EnumArt::Kebab:
        case EnumArt::Aztec:
        case EnumArt::Alban:
        case EnumArt::Aztec2:
        case EnumArt::Bomb:
        case EnumArt::Plant:
        case EnumArt::Wasteland:
            return 16;
        case EnumArt::Pool:
        case EnumArt::Courbet:
        case EnumArt::Sea:
        case EnumArt::Sunset:
        case EnumArt::Creebet:
            return 16;
        case EnumArt::Wanderer:
        case EnumArt::Graham:
            return 32;
        case EnumArt::Match:
        case EnumArt::Bust:
        case EnumArt::Stage:
        case EnumArt::Void:
        case EnumArt::SkullAndRoses:
            return 32;
        case EnumArt::Fighters:
            return 32;
        case EnumArt::Pointer:
        case EnumArt::Pigscene:
        case EnumArt::BurningSkull:
            return 64;
        case EnumArt::Skeleton:
        case EnumArt::DonkeyKong:
            return 48;
        case EnumArt::Count:
            break;
    }
    return 0;
}

inline int enumArtOffsetX(EnumArt art)
{
    switch (art)
    {
        case EnumArt::Kebab:
            return 0;
        case EnumArt::Aztec:
            return 16;
        case EnumArt::Alban:
            return 32;
        case EnumArt::Aztec2:
            return 48;
        case EnumArt::Bomb:
            return 64;
        case EnumArt::Plant:
            return 80;
        case EnumArt::Wasteland:
            return 96;
        case EnumArt::Pool:
            return 0;
        case EnumArt::Courbet:
            return 32;
        case EnumArt::Sea:
            return 64;
        case EnumArt::Sunset:
            return 96;
        case EnumArt::Creebet:
            return 128;
        case EnumArt::Wanderer:
            return 0;
        case EnumArt::Graham:
            return 16;
        case EnumArt::Match:
            return 0;
        case EnumArt::Bust:
            return 32;
        case EnumArt::Stage:
            return 64;
        case EnumArt::Void:
            return 96;
        case EnumArt::SkullAndRoses:
            return 128;
        case EnumArt::Fighters:
            return 0;
        case EnumArt::Pointer:
            return 0;
        case EnumArt::Pigscene:
            return 64;
        case EnumArt::BurningSkull:
            return 128;
        case EnumArt::Skeleton:
            return 192;
        case EnumArt::DonkeyKong:
            return 192;
        case EnumArt::Count:
            break;
    }
    return 0;
}

inline int enumArtOffsetY(EnumArt art)
{
    switch (art)
    {
        case EnumArt::Kebab:
        case EnumArt::Aztec:
        case EnumArt::Alban:
        case EnumArt::Aztec2:
        case EnumArt::Bomb:
        case EnumArt::Plant:
        case EnumArt::Wasteland:
            return 0;
        case EnumArt::Pool:
        case EnumArt::Courbet:
        case EnumArt::Sea:
        case EnumArt::Sunset:
        case EnumArt::Creebet:
            return 32;
        case EnumArt::Wanderer:
        case EnumArt::Graham:
            return 64;
        case EnumArt::Match:
        case EnumArt::Bust:
        case EnumArt::Stage:
        case EnumArt::Void:
        case EnumArt::SkullAndRoses:
            return 128;
        case EnumArt::Fighters:
            return 96;
        case EnumArt::Pointer:
        case EnumArt::Pigscene:
        case EnumArt::BurningSkull:
            return 192;
        case EnumArt::Skeleton:
            return 64;
        case EnumArt::DonkeyKong:
            return 112;
        case EnumArt::Count:
            break;
    }
    return 0;
}

inline int enumArtMaxTitleLength()
{
    return static_cast<int>(std::string("SkullAndRoses").length());
}

inline EnumArt enumArtAll(std::size_t i)
{
    static const EnumArt allArt[] = {
        EnumArt::Kebab, EnumArt::Aztec, EnumArt::Alban, EnumArt::Aztec2, EnumArt::Bomb,
        EnumArt::Plant, EnumArt::Wasteland, EnumArt::Pool, EnumArt::Courbet, EnumArt::Sea,
        EnumArt::Sunset, EnumArt::Creebet, EnumArt::Wanderer, EnumArt::Graham, EnumArt::Match,
        EnumArt::Bust, EnumArt::Stage, EnumArt::Void, EnumArt::SkullAndRoses, EnumArt::Fighters,
        EnumArt::Pointer, EnumArt::Pigscene, EnumArt::BurningSkull, EnumArt::Skeleton, EnumArt::DonkeyKong,
    };
    return allArt[i];
}

inline std::size_t enumArtAllCount()
{
    return 25;
}

} // namespace RevisionEngine
