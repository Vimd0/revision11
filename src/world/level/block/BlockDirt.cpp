#include "world/level/block/BlockDirt.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockDirt::BlockDirt(int i, int j) : Block(i, j, Material::ground)
{
}

} // namespace RevisionEngine
