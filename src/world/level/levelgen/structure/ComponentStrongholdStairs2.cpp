#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"

#include "world/level/levelgen/structure/ComponentStrongholdPortalRoom.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentStrongholdStairs2::ComponentStrongholdStairs2(int i, RevisionEngine::util::Random& random, int j, int k) : ComponentStrongholdStairs(0, random, j, k), field_35038_a(nullptr), field_40009_b(nullptr), field_35037_b()
{
    (void)i;
}

ChunkPosition ComponentStrongholdStairs2::func_40008_a_() const
{
    if (field_40009_b != nullptr)
    {
        return field_40009_b->func_40008_a_();
    }
    else
    {
        return StructureComponent::func_40008_a_();
    }
}

} // namespace RevisionEngine
