#pragma once

#include <array>

namespace RevisionEngine
{

class EntityPlayer;
class MapData;

// A map decoration icon placed on the map.
class MapInfo
{
public:
    EntityPlayer* entityplayerObj;
    std::array<int, 128> field_28119_b;
    std::array<int, 128> field_28124_c;
    MapData* mapDataObj;
    int pointerIcon;

    MapInfo(MapData* mapdata, EntityPlayer* entityplayer, int iconIndex);

private:
    int field_28122_e;
    int field_28121_f;
};

} // namespace RevisionEngine
