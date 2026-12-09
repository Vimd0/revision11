#include "client/map/MapInfo.h"

namespace RevisionEngine
{

MapInfo::MapInfo(MapData* mapdata, EntityPlayer* entityplayer, int iconIndex) : mapDataObj(mapdata), field_28122_e(0), field_28121_f(0), entityplayerObj(entityplayer), pointerIcon(iconIndex)
{
    for (int i = 0; i < 128; i++)
    {
        field_28119_b[i] = 0;
        field_28124_c[i] = 127;
    }
}

} // namespace RevisionEngine
