#pragma once

#include "world/level/levelgen/structure/ComponentVillageWell.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class StructureVillagePieceWeight;
class WorldChunkManager;

// Well piece that starts a village.
class ComponentVillageStartPiece : public ComponentVillageWell
{
public:
    WorldChunkManager* worldChunkMngr;
    int field_35109_b;
    StructureVillagePieceWeight* structVillagePieceWeight;
    std::vector<StructureVillagePieceWeight*>* structureVillageWeightedPieceList;
    std::vector<StructureComponent*> field_35108_e;
    std::vector<StructureComponent*> field_35106_f;

    ComponentVillageStartPiece(WorldChunkManager* worldchunkmanager, int i, RevisionEngine::util::Random& random, int j, int k, std::vector<StructureVillagePieceWeight*>* arraylist, int l);

    WorldChunkManager* getWorldChunkMngr();
};

} // namespace RevisionEngine

