#include "world/level/material/MaterialTransparent.h"

namespace RevisionEngine
{

MaterialTransparent::MaterialTransparent(const MapColor& mapColor) : Material(mapColor)
{
    setIsGroundCover();
}

bool MaterialTransparent::isSolid() const
{
    return false;
}

bool MaterialTransparent::getCanBlockGrass() const
{
    return false;
}

bool MaterialTransparent::getIsSolid() const
{
    return false;
}

} // namespace RevisionEngine
