#include "world/StructureVillageStart.h"

#include <vector>

#include "world/ComponentVillageRoadPiece.h"
#include "world/ComponentVillageStartPiece.h"
#include "world/StructureComponent.h"
#include "world/StructureVillagePieces.h"
#include "world/StructureVillagePieceWeight.h"
#include "world/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureVillageStart::StructureVillageStart(World* world, RevisionEngine::util::Random& random, int i, int j, int k) : StructureStart(), hasMoreThanTwoComponents(false)
{
    int l = k;
    std::vector<StructureVillagePieceWeight*>* arraylist = StructureVillagePieces::getStructureVillageWeightedPieceList(random, l);
    ComponentVillageStartPiece* componentvillagestartpiece = new ComponentVillageStartPiece(world->getWorldChunkManager(), 0, random, (i << 4) + 2, (j << 4) + 2, arraylist, l);
    components.push_back(componentvillagestartpiece);
    componentvillagestartpiece->buildComponent(componentvillagestartpiece, components, random);
    std::vector<StructureComponent*>& arraylist1 = componentvillagestartpiece->field_35106_f;
    std::vector<StructureComponent*>& arraylist2 = componentvillagestartpiece->field_35108_e;
    while (!arraylist1.empty() || !arraylist2.empty())
    {
        if (!arraylist1.empty())
        {
            int i1 = random.nextInt(static_cast<int>(arraylist1.size()));
            StructureComponent* structurecomponent = arraylist1[i1];
            arraylist1.erase(arraylist1.begin() + i1);
            structurecomponent->buildComponent(componentvillagestartpiece, components, random);
        }
        else
        {
            int j1 = random.nextInt(static_cast<int>(arraylist2.size()));
            StructureComponent* structurecomponent1 = arraylist2[j1];
            arraylist2.erase(arraylist2.begin() + j1);
            structurecomponent1->buildComponent(componentvillagestartpiece, components, random);
        }
    }

    updateBoundingBox();
    int k1 = 0;
    for (auto* structurecomponent2 : components)
    {
        if (dynamic_cast<ComponentVillageRoadPiece*>(structurecomponent2) == nullptr)
        {
            k1++;
        }
    }
    hasMoreThanTwoComponents = k1 > 2;
}

bool StructureVillageStart::isSizeableStructure()
{
    return hasMoreThanTwoComponents;
}

} // namespace RevisionEngine
