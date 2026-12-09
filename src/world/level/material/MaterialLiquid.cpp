#include "world/level/material/MaterialLiquid.h"

namespace RevisionEngine
{

MaterialLiquid::MaterialLiquid(const MapColor& mapColor) : Material(mapColor)
{
    setIsGroundCover();
    setNoPushMobility();
}

bool MaterialLiquid::getIsLiquid() const
{
    return true;
}

bool MaterialLiquid::getIsSolid() const
{
    return false;
}

bool MaterialLiquid::isSolid() const
{
    return false;
}

} // namespace RevisionEngine
