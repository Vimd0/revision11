#include "world/level/block/BlockGrass.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/levelgen/WorldGenBeta.h"
#include "world/level/biome/BiomePalette.h"
#include "world/level/ColorizerGrass.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockGrass::BlockGrass(int i) : Block(i, Material::grass)
{
    blockIndexInTexture = 3;
    setTickOnLoad(true);
}

int BlockGrass::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    if (i == 1)
    {
        return 0;
    }
    return i != 0 ? 3 : 2;
}

int BlockGrass::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l == 1)
    {
        return 0;
    }
    if (l == 0)
    {
        return 2;
    }
    Material* material = iblockaccess->getBlockMaterial(i, j + 1, k);
    return material != Material::snow && material != Material::craftedSnow ? 3 : 68;
}

int BlockGrass::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::GRASS;
    }
    WorldChunkManager* manager = iblockaccess->getWorldChunkManager();
    if (dynamic_cast<WorldChunkManagerBeta*>(manager) != nullptr)
    {
        // b1.7.3's BlockGrass samples one climate point; the 3x3 average is the Java 1.1 tint path.
        BiomeGenBase* biome = manager->getBiomeGenAt(i, k);
        return biome != nullptr ? biome->getGrassColorAtCoords(iblockaccess, i, j, k) : getBlockColor();
    }
    int l = 0;
    int i1 = 0;
    int j1 = 0;
    for (int k1 = -1; k1 <= 1; k1++)
    {
        for (int l1 = -1; l1 <= 1; l1++)
        {
            int i2 = iblockaccess->getWorldChunkManager()->getBiomeGenAt(i + l1, k + k1)->getGrassColorAtCoords(iblockaccess, i + l1, j, k + k1);
            l += (i2 & 0xff0000) >> 16;
            i1 += (i2 & 0xff00) >> 8;
            j1 += i2 & 0xff;
        }
    }
    return (l / 9 & 0xff) << 16 | (i1 / 9 & 0xff) << 8 | j1 / 9 & 0xff;
}

int BlockGrass::getBlockColor()
{
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::GRASS;
    }
    double d = 0.5;
    double d1 = 1.0;
    return RevisionEngine::util::ColorizerGrass::getGrassColor(d, d1);
}

int BlockGrass::getRenderColor(int i)
{
    (void)i;
    return getBlockColor();
}

int BlockGrass::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    return Block::dirt->idDropped(0, random, j);
}

void BlockGrass::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    if (world->getBlockLightValue(i, j + 1, k) < 4 && Block::lightOpacity[static_cast<std::size_t>(world->getBlockId(i, j + 1, k))] > 2)
    {
        world->setBlockWithNotify(i, j, k, Block::dirt->blockID);
    }
    else if (world->getBlockLightValue(i, j + 1, k) >= 9)
    {
        for (int l = 0; l < 4; l++)
        {
            int i1 = (i + random.nextInt(3)) - 1;
            int j1 = (j + random.nextInt(5)) - 3;
            int k1 = (k + random.nextInt(3)) - 1;
            int l1 = world->getBlockId(i1, j1 + 1, k1);
            if (world->getBlockId(i1, j1, k1) == Block::dirt->blockID && world->getBlockLightValue(i1, j1 + 1, k1) >= 4 && Block::lightOpacity[static_cast<std::size_t>(l1)] <= 2)
            {
                world->setBlockWithNotify(i1, j1, k1, ((Block*)Block::grass)->blockID);
            }
        }
    }
}

} // namespace RevisionEngine
