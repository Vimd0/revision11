#include "world/level/block/BlockMycelium.h"

#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockMycelium::BlockMycelium(int i) : Block(i, Material::grass)
{
    blockIndexInTexture = 77;
    setTickOnLoad(true);
}

int BlockMycelium::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    if (i == 1)
    {
        return 78;
    }
    return i != 0 ? 77 : 2;
}

int BlockMycelium::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l == 1)
    {
        return 78;
    }
    if (l == 0)
    {
        return 2;
    }
    Material* material = iblockaccess->getBlockMaterial(i, j + 1, k);
    return material != Material::snow && material != Material::craftedSnow ? 77 : 68;
}

void BlockMycelium::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    if (world->getBlockLightValue(i, j + 1, k) < 4 && Block::lightOpacity[world->getBlockId(i, j + 1, k)] > 2)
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
            if (world->getBlockId(i1, j1, k1) == Block::dirt->blockID && world->getBlockLightValue(i1, j1 + 1, k1) >= 4 && Block::lightOpacity[l1] <= 2)
            {
                world->setBlockWithNotify(i1, j1, k1, blockID);
            }
        }
    }
}

void BlockMycelium::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    Block::randomDisplayTick(world, i, j, k, random);
    if (random.nextInt(10) == 0)
    {
        world->spawnParticle("townaura", static_cast<double>(static_cast<float>(i) + random.nextFloat()), static_cast<double>(static_cast<float>(j) + 1.1f), static_cast<double>(static_cast<float>(k) + random.nextFloat()), 0.0, 0.0, 0.0);
    }
}

int BlockMycelium::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    return Block::dirt->idDropped(0, random, j);
}

} // namespace RevisionEngine
