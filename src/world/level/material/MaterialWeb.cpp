#include "world/level/material/MaterialWeb.h"

namespace RevisionEngine
{

MaterialWeb::MaterialWeb(const MapColor& mapColor) : Material(mapColor)
{
}

bool MaterialWeb::getIsSolid() const
{
    return false;
}

} // namespace RevisionEngine
