#include "world/level/block/BlockNetherrack.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockNetherrack::BlockNetherrack(int i, int j) : Block(i, j, Material::rock)
{
}

} // namespace RevisionEngine
