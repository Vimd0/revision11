#pragma once

#include <array>

namespace RevisionEngine
{

// Map colour entries used when drawing maps.
class MapColor
{
public:
    MapColor(int index, int value);

    static std::array<MapColor*, 16> mapColorArray;

    static MapColor airColor;
    static MapColor grassColor;
    static MapColor sandColor;
    static MapColor clothColor;
    static MapColor tntColor;
    static MapColor iceColor;
    static MapColor ironColor;
    static MapColor foliageColor;
    static MapColor snowColor;
    static MapColor clayColor;
    static MapColor dirtColor;
    static MapColor stoneColor;
    static MapColor waterColor;
    static MapColor woodColor;

    const int colorValue;
    const int colorIndex;
};

} // namespace RevisionEngine
