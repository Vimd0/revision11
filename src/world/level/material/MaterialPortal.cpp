#include "world/level/material/MaterialPortal.h"

namespace RevisionEngine
{

MaterialPortal::MaterialPortal(const MapColor& mapColor) : Material(mapColor)
{
}

bool MaterialPortal::isSolid() const
{
    return false;
}

bool MaterialPortal::getCanBlockGrass() const
{
    return false;
}

bool MaterialPortal::getIsSolid() const
{
    return false;
}

} // namespace RevisionEngine
