#pragma once

#include "world/level/levelgen/structure/MapGenStructure.h"

namespace RevisionEngine
{

class StructureStart;

class MapGenMineshaft : public MapGenStructure
{
public:
    MapGenMineshaft();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    StructureStart* getStructureStart(int i, int j) override;
};

} // namespace RevisionEngine

