#include "world/ComponentVillageStartPiece.h"

#include "world/StructureVillagePieceWeight.h"
#include "world/WorldChunkManager.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentVillageStartPiece::ComponentVillageStartPiece(WorldChunkManager* worldchunkmanager, int i, RevisionEngine::util::Random& random, int j, int k, std::vector<StructureVillagePieceWeight*>* arraylist, int l) : ComponentVillageWell(0, random, j, k), worldChunkMngr(worldchunkmanager), field_35109_b(l), structVillagePieceWeight(nullptr), structureVillageWeightedPieceList(arraylist), field_35108_e(), field_35106_f()
{
    (void)i;
}

WorldChunkManager* ComponentVillageStartPiece::getWorldChunkMngr()
{
    return worldChunkMngr;
}

} // namespace RevisionEngine
