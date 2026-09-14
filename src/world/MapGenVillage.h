#pragma once

#include "world/MapGenStructure.h"

#include <vector>

namespace RevisionEngine
{

class BiomeGenBase;
class StructureStart;

    class MapGenVillage : public MapGenStructure
{
    public:
        MapGenVillage(int i);

        static std::vector<BiomeGenBase*>& villageSpawnBiomes();

protected:
    bool canSpawnStructureAtCoords(int i, int j) override;
    StructureStart* getStructureStart(int i, int j) override;

private:
    const int field_46060_f;
};

} // namespace RevisionEngine

