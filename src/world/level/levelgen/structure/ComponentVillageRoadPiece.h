#pragma once

#include "world/level/levelgen/structure/ComponentVillage.h"

namespace RevisionEngine
{

// Base class for village road pieces.
class ComponentVillageRoadPiece : public ComponentVillage
{
protected:
    ComponentVillageRoadPiece(int i);
};

} // namespace RevisionEngine

