#pragma once

#include <cstdint>

namespace RevisionEngine
{

class MapData;

// One pixel update for a map, with position and colour.
class MapCoord
{
public:
    std::int8_t field_28217_a;
    std::int8_t field_28216_b;
    std::int8_t field_28220_c;
    std::int8_t field_28219_d;
    MapData* field_28218_e;

    MapCoord(MapData* mapdata, std::int8_t byte0, std::int8_t byte1, std::int8_t byte2, std::int8_t byte3);
};

} // namespace RevisionEngine
