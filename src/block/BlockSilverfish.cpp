#include "block/BlockSilverfish.h"

#include "entity/EntitySilverfish.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "world/World.h"

namespace RevisionEngine
{

BlockSilverfish::BlockSilverfish(int i) : Block(i, 1, Material::clay)
{
    setHardness(0.0f);
}

int BlockSilverfish::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (j == 1)
    {
        return Block::cobblestone->blockIndexInTexture;
    }
    if (j == 2)
    {
        return Block::stoneBrick->blockIndexInTexture;
    }
    else
    {
        return Block::stone->blockIndexInTexture;
    }
}

int BlockSilverfish::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

void BlockSilverfish::onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l)
{
    (void)l;
    if (!world->multiplayerWorld)
    {
        EntitySilverfish* entitysilverfish = new EntitySilverfish(world);
        entitysilverfish->setLocationAndAngles(static_cast<double>(i) + 0.5, static_cast<double>(j), static_cast<double>(k) + 0.5, 0.0f, 0.0f);
        world->spawnEntityInWorld(entitysilverfish);
        entitysilverfish->spawnExplosionParticle();
    }

    Block::onBlockDestroyedByPlayer(world, i, j, k, l);
}

bool BlockSilverfish::getPosingIdByMetadata(int i)
{
    return i == Block::stone->blockID || i == Block::cobblestone->blockID || i == Block::stoneBrick->blockID;
}

int BlockSilverfish::func_35304_f(int i)
{
    if (i == Block::cobblestone->blockID)
    {
        return 1;
    }
    return i != Block::stoneBrick->blockID ? 0 : 2;
}

ItemStack* BlockSilverfish::createStackedBlock(int i)
{
    Block* block = Block::stone;
    if (i == 1)
    {
        block = Block::cobblestone;
    }
    if (i == 2)
    {
        block = Block::stoneBrick;
    }
    return new ItemStack(block);
}

} // namespace RevisionEngine
