#include "world/StructureStrongholdStart.h"

#include "world/ComponentStrongholdStairs2.h"
#include "world/StructureComponent.h"
#include "world/StructureStrongholdPieces.h"
#include "world/World.h"
#include "util/Random.h"

#include <vector>

namespace RevisionEngine
{

StructureStrongholdStart::StructureStrongholdStart(World* world, RevisionEngine::util::Random& random, int i, int j) : StructureStart()
{
    StructureStrongholdPieces::prepareStructurePieces();
    ComponentStrongholdStairs2* componentstrongholdstairs2 = new ComponentStrongholdStairs2(0, random, (i << 4) + 2, (j << 4) + 2);
    components.push_back(componentstrongholdstairs2);
    componentstrongholdstairs2->buildComponent(componentstrongholdstairs2, components, random);
    std::vector<StructureComponent*>& arraylist = componentstrongholdstairs2->field_35037_b;
    StructureComponent* structurecomponent;
    while (!arraylist.empty())
    {
        int k = random.nextInt(static_cast<int>(arraylist.size()));
        structurecomponent = arraylist[k];
        arraylist.erase(arraylist.begin() + k);
        structurecomponent->buildComponent(componentstrongholdstairs2, components, random);
    }

    updateBoundingBox();
    markAvailableHeight(world, random, 10);
}

} // namespace RevisionEngine
