#include "world/level/material/MaterialLogic.h"

namespace RevisionEngine
{

MaterialLogic::MaterialLogic(const MapColor& mapColor) : Material(mapColor)
{
}

bool MaterialLogic::isSolid() const
{
    return false;
}

bool MaterialLogic::getCanBlockGrass() const
{
    return false;
}

bool MaterialLogic::getIsSolid() const
{
    return false;
}

} // namespace RevisionEngine
