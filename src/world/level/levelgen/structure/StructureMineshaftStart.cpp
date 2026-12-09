#include "world/level/levelgen/structure/StructureMineshaftStart.h"

#include <vector>

#include "world/level/levelgen/structure/ComponentMineshaftRoom.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

StructureMineshaftStart::StructureMineshaftStart(World* world, RevisionEngine::util::Random& random, int i, int j) : StructureStart()
{
    ComponentMineshaftRoom* componentmineshaftroom = new ComponentMineshaftRoom(0, random, (i << 4) + 2, (j << 4) + 2);
    components.push_back(componentmineshaftroom);
    componentmineshaftroom->buildComponent(componentmineshaftroom, components, random);
    updateBoundingBox();
    markAvailableHeight(world, random, 10);
}

} // namespace RevisionEngine
