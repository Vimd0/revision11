#include "world/level/block/BlockStep.h"

#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"

namespace RevisionEngine
{

const std::string BlockStep::blockStepTypes[6] = { "stone", "sand", "wood", "cobble", "brick", "smoothStoneBrick" };

BlockStep::BlockStep(int i, bool flag) : Block(i, 6, Material::rock), blockType(flag)
{
    if (!flag)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
    }
    else
    {
        opaqueCubeLookup[i] = true;
    }
    setLightOpacity(255);
}

int BlockStep::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (j == 0)
    {
        return i > 1 ? 5 : 6;
    }
    if (j == 1)
    {
        if (i == 0)
        {
            return 208;
        }
        return i != 1 ? 192 : 176;
    }
    if (j == 2)
    {
        return 4;
    }
    if (j == 3)
    {
        return 16;
    }
    if (j == 4)
    {
        return Block::brick->blockIndexInTexture;
    }
    if (j == 5)
    {
        return Block::stoneBrick->blockIndexInTexture;
    }
    else
    {
        return 6;
    }
}

int BlockStep::getBlockTextureFromSide(int i)
{
    return getBlockTextureFromSideAndMetadata(i, 0);
}

bool BlockStep::isOpaqueCube()
{
    return blockType;
}

int BlockStep::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::stairSingle->blockID;
}

int BlockStep::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return !blockType ? 1 : 2;
}

int BlockStep::damageDropped(int i)
{
    return i;
}

bool BlockStep::renderAsNormalBlock()
{
    return blockType;
}

ItemStack* BlockStep::createStackedBlock(int i)
{
    return new ItemStack(Block::stairSingle->blockID, 1, i);
}

} // namespace RevisionEngine
