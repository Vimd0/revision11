#include "world/level/block/BlockOre.h"

#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "util/MathHelper.h"
#include "world/level/World.h"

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

void BlockOre::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, i1);

    if (idDropped(l, *world->rand, i1) != blockID)
    {
        int j1 = 0;

        if (blockID == Block::oreCoal->blockID)
        {
            j1 = util::MathHelper::getRandomIntegerInRange(*world->rand, 0, 2);
        }
        else if (blockID == Block::oreDiamond->blockID)
        {
            j1 = util::MathHelper::getRandomIntegerInRange(*world->rand, 3, 7);
        }
        else if (blockID == Block::oreLapis->blockID)
        {
            j1 = util::MathHelper::getRandomIntegerInRange(*world->rand, 2, 5);
        }

        dropXpOnBlockBreak(world, i, j, k, j1);
    }
}

} // namespace RevisionEngine
