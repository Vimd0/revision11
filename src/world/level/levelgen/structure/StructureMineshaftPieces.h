#pragma once

#include "world/level/levelgen/structure/StructurePieceTreasure.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class StructureComponent;

// Builds the corridors, crossings and stairs of a mineshaft.
class StructureMineshaftPieces
{
public:
    static StructureComponent* getNextComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static std::vector<StructurePieceTreasure*>& getTreasurePieces();

private:
    static StructureComponent* getRandomComponent(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static StructureComponent* getNextMineShaftComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
};

} // namespace RevisionEngine

