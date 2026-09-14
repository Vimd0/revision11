#include "block/BlockOre.h"

#include "item/Item.h"
#include "block/Material.h"

namespace RevisionEngine
{

BlockOre::BlockOre(int i, int j) : Block(i, j, Material::rock)
{
}

int BlockOre::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    if (blockID == Block::oreCoal->blockID)
    {
        return Item::coal->shiftedIndex;
    }
    if (blockID == Block::oreDiamond->blockID)
    {
        return Item::diamond->shiftedIndex;
    }
    if (blockID == Block::oreLapis->blockID)
    {
        return Item::dyePowder->shiftedIndex;
    }
    else
    {
        return blockID;
    }
}

int BlockOre::quantityDropped(RevisionEngine::util::Random& random)
{
    if (blockID == Block::oreLapis->blockID)
    {
        return 4 + random.nextInt(5);
    }
    else
    {
        return 1;
    }
}

int BlockOre::quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random)
{
    if (i > 0 && blockID != idDropped(0, random, i))
    {
        int j = random.nextInt(i + 2) - 1;
        if (j < 0)
        {
            j = 0;
        }
        return quantityDropped(random) * (j + 1);
    }
    else
    {
        return quantityDropped(random);
    }
}

int BlockOre::damageDropped(int i)
{
    (void)i;
    return blockID != Block::oreLapis->blockID ? 0 : 4;
}

} // namespace RevisionEngine
