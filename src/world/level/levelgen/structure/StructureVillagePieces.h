#pragma once

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ComponentVillage;
class ComponentVillageStartPiece;
class StructureComponent;
class StructureVillagePieceWeight;

// Builds the houses and paths of a village.
class StructureVillagePieces
{
public:
    StructureVillagePieces();

    static std::vector<StructureVillagePieceWeight*>* getStructureVillageWeightedPieceList(RevisionEngine::util::Random& random, int i);
    static StructureComponent* getNextStructureComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static StructureComponent* getNextStructureComponentVillagePath(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);

private:
    static int getAvailablePieceWeight(std::vector<StructureVillagePieceWeight*>& arraylist);
    static ComponentVillage* getVillageComponentFromWeightedPiece(StructureVillagePieceWeight* structurevillagepieceweight, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static ComponentVillage* getNextVillageComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static StructureComponent* getNextVillageStructureComponent(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
    static StructureComponent* getNextComponentVillagePath(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1);
};

} // namespace RevisionEngine

