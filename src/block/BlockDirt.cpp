#include "block/BlockDirt.h"

#include "block/Material.h"

namespace RevisionEngine
{

BlockDirt::BlockDirt(int i, int j) : Block(i, j, Material::ground)
{
}

} // namespace RevisionEngine
