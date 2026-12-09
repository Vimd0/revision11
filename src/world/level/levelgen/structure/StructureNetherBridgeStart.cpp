#include "world/level/levelgen/structure/StructureNetherBridgeStart.h"

#include "world/level/levelgen/structure/ComponentNetherBridgeStartPiece.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureNetherBridgeEnd.h"
#include "world/level/World.h"
#include "util/Random.h"

#include <algorithm>
#include <vector>

namespace RevisionEngine
{

StructureNetherBridgeStart::StructureNetherBridgeStart(World* world, RevisionEngine::util::Random& random, int i, int j)
{
    ComponentNetherBridgeStartPiece* startPiece = new ComponentNetherBridgeStartPiece(random, (i << 4) + 2, (j << 4) + 2);
    components.push_back(startPiece);
    startPiece->buildComponent(startPiece, components, random);

    StructureComponent* lastComponent;
    auto& pendingList = startPiece->field_40034_d;
    while (!pendingList.empty())
    {
        int k = random.nextInt(static_cast<int>(pendingList.size()));
        lastComponent = pendingList[k];
        pendingList.erase(pendingList.begin() + k);
        lastComponent->buildComponent(startPiece, components, random);
    }

    updateBoundingBox();
    func_40559_a(world, random, 48, 70);
}

} // namespace RevisionEngine
