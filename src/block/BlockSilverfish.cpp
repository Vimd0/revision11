#include "block/BlockSilverfish.h"

#include "item/ItemStack.h"
#include "block/Material.h"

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
