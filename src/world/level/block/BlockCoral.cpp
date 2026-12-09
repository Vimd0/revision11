#include "world/level/block/BlockCoral.h"

#include "world/level/IBlockAccess.h"

#include <cstdint>

namespace RevisionEngine
{

BlockCoral::BlockCoral(int i, int j) : BlockLeavesBase(i, j, Material::coral, true), baseIndexInPNG(j)
{
    const float f = 0.0625f;
    setBlockBounds(0.0f - f, 0.0f - f, 0.0f - f, 1.0f + f, 1.0f + f, 1.0f + f);
}

bool BlockCoral::isOpaqueCube()
{
    return !graphicsLevel;
}

int BlockCoral::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    (void)j;
    return blockIndexInTexture;
}

void BlockCoral::setGraphicsLevel(bool flag)
{
    graphicsLevel = flag;
    blockIndexInTexture = baseIndexInPNG + (flag ? 0 : 1);
}

int BlockCoral::getRenderColor(int i)
{
    (void)i;
    return 0xFFFFFF;
}

int BlockCoral::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    (void)iblockaccess;
    const std::uint32_t x = static_cast<std::uint32_t>(i);
    const std::uint32_t y = static_cast<std::uint32_t>(j);
    const std::uint32_t z = static_cast<std::uint32_t>(k);
    const std::uint32_t hash = x * x * 3187961u + x * 987243u + y * y * 43297126u + y * 987121u + z * z * 927469861u + z * 1861u;
    return static_cast<int>(hash & 0xFFFFFFu);
}

} // namespace RevisionEngine
