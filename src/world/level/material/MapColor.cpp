#include "world/level/material/MapColor.h"

namespace RevisionEngine
{

MapColor::MapColor(int index, int value) : colorValue(value), colorIndex(index)
{
    mapColorArray[colorIndex] = this;
}

std::array<MapColor*, 16> MapColor::mapColorArray{};

MapColor MapColor::airColor{0, 0};
MapColor MapColor::grassColor{1, 0x7fb238};
MapColor MapColor::sandColor{2, 0xf7e9a3};
MapColor MapColor::clothColor{3, 0xa7a7a7};
MapColor MapColor::tntColor{4, 0xff0000};
MapColor MapColor::iceColor{5, 0xa0a0ff};
MapColor MapColor::ironColor{6, 0xa7a7a7};
MapColor MapColor::foliageColor{7, 31744};
MapColor MapColor::snowColor{8, 0xffffff};
MapColor MapColor::clayColor{9, 0xa4a8b8};
MapColor MapColor::dirtColor{10, 0xb76a2f};
MapColor MapColor::stoneColor{11, 0x707070};
MapColor MapColor::waterColor{12, 0x4040ff};
MapColor MapColor::woodColor{13, 0x685332};

} // namespace RevisionEngine
