#include "client/map/MapCoord.h"

namespace RevisionEngine
{

MapCoord::MapCoord(MapData* mapdata, std::int8_t byte0, std::int8_t byte1, std::int8_t byte2, std::int8_t byte3) : field_28218_e(mapdata)
{
    field_28217_a = byte0;
    field_28216_b = byte1;
    field_28220_c = byte2;
    field_28219_d = byte3;
}

} // namespace RevisionEngine
