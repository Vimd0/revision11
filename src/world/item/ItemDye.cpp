#include "world/item/ItemDye.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockCloth.h"
#include "world/level/block/BlockCrops.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockMushroom.h"
#include "world/level/block/BlockSapling.h"
#include "world/level/block/BlockStem.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/animal/EntitySheep.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

const std::array<std::string, 16> ItemDye::dyeColorNames = { "black", "red", "green", "brown", "blue", "purple", "cyan", "silver", "gray", "pink", "lime", "yellow", "lightBlue", "magenta", "orange", "white"};

const std::array<int, 16> ItemDye::dyeColors = { 0x1e1b1b, 0xb3312c, 0x3b511a, 0x51301a, 0x253192, 0x7b2fbe, 0x287697, 0x287697, 0x434343, 0xd88198, 0x41cd34, 0xdecf2a, 0x6689d3, 0xc354cd, 0xeb8844, 0xf0f0f0};

namespace
{
// Restores a dye stack after a creative-mode use.
class CreativeDyeGuard
{
public:
    CreativeDyeGuard(ItemStack* itemstack, EntityPlayer* entityplayer) : stack(itemstack), count(itemstack != nullptr ? itemstack->stackSize : 0), infinite(itemstack != nullptr && entityplayer != nullptr && entityplayer->capabilities != nullptr && entityplayer->capabilities->depleteBuckets)
    {
    }

    ~CreativeDyeGuard()
    {
        if (infinite)
        {
            stack->stackSize = count;
        }
    }

private:
    ItemStack* stack;
    int count;
    bool infinite;
};
} // namespace

ItemDye::ItemDye(int i) : Item(i)
{
    setHasSubtypes(true);
    setMaxDamage(0);
}

int ItemDye::getIconFromDamage(int i)
{
    int j = RevisionEngine::util::MathHelper::clamp_int(i, 0, 15);
    return iconIndex + (j % 8) * 16 + j / 8;
}

std::string ItemDye::getItemNameIS(ItemStack* itemstack)
{
    int i = RevisionEngine::util::MathHelper::clamp_int(itemstack->getItemDamage(), 0, 15);
    return Item::getItemName() + "." + dyeColorNames[i];
}

bool ItemDye::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    (void)l;
    CreativeDyeGuard dyeGuard(itemstack, entityplayer);
    if (world->isPocketWorldFeature())
    {
        if (itemstack->getItemDamage() != 15)
        {
            return false;
        }
        int i1 = world->getBlockId(i, j, k);
        if (i1 == Block::sapling->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockSapling*)Block::sapling)->growTree(world, i, j, k, world->rand);
            }
            itemstack->stackSize--;
            return true;
        }
        if (i1 == Block::melonStem->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockStem*)Block::blocksList[i1])->fertilizeStem(world, i, j, k);
            }
            itemstack->stackSize--;
            return true;
        }
        if (i1 == Block::crops->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockCrops*)Block::crops)->fertilize(world, i, j, k);
            }
            itemstack->stackSize--;
            return true;
        }
        if (i1 == Block::grass->blockID)
        {
            if (!world->multiplayerWorld)
            {
                for (int j1 = 0; j1 < 32; j1++)
                {
                    int k1 = i;
                    int l1 = j + 1;
                    int i2 = k;
                    bool invalid = false;
                    for (int j2 = 0; j2 < j1 / 16; j2++)
                    {
                        k1 += world->rand->nextInt(3) - 1;
                        l1 += (world->rand->nextInt(3) - 1) * world->rand->nextInt(3) / 2;
                        i2 += world->rand->nextInt(3) - 1;
                        if (world->getBlockId(k1, l1 - 1, i2) != Block::grass->blockID || world->isBlockNormalCube(k1, l1, i2))
                        {
                            invalid = true;
                            break;
                        }
                    }
                    if (invalid)
                    {
                        continue;
                    }
                    if (world->getBlockId(k1, l1, i2) != 0)
                    {
                        continue;
                    }
                    if (world->rand->nextInt(3) != 0)
                    {
                        world->setBlockWithNotify(k1, l1, i2, Block::plantYellow->blockID);
                    }
                    else
                    {
                        world->setBlockWithNotify(k1, l1, i2, Block::plantRed->blockID);
                    }
                }
            }
            itemstack->stackSize--;
            return true;
        }
        return false;
    }
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    if (itemstack->getItemDamage() == 15)
    {
        int i1 = world->getBlockId(i, j, k);
        if (i1 == Block::sapling->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockSapling*)Block::sapling)->growTree(world, i, j, k, world->rand);
                itemstack->stackSize--;
            }
            return true;
        }
        if (i1 == Block::mushroomBrown->blockID || i1 == Block::mushroomRed->blockID)
        {
            if (!world->multiplayerWorld && ((BlockMushroom*)Block::blocksList[i1])->fertilizeMushroom(world, i, j, k, world->rand))
            {
                itemstack->stackSize--;
            }
            return true;
        }
        if (i1 == Block::melonStem->blockID || i1 == Block::pumpkinStem->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockStem*)Block::blocksList[i1])->fertilizeStem(world, i, j, k);
                itemstack->stackSize--;
            }
            return true;
        }
        if (i1 == Block::crops->blockID)
        {
            if (!world->multiplayerWorld)
            {
                ((BlockCrops*)Block::crops)->fertilize(world, i, j, k);
                itemstack->stackSize--;
            }
            return true;
        }
        if (i1 == Block::grass->blockID)
        {
            if (!world->multiplayerWorld)
            {
                itemstack->stackSize--;
                bool broke = false;
                for (int j1 = 0; j1 < 128 && !broke; j1++)
                {
                    int k1 = i;
                    int l1 = j + 1;
                    int i2 = k;
                    for (int j2 = 0; j2 < j1 / 16; j2++)
                    {
                        k1 += Item::itemRand.nextInt(3) - 1;
                        l1 += (Item::itemRand.nextInt(3) - 1) * Item::itemRand.nextInt(3) / 2;
                        i2 += Item::itemRand.nextInt(3) - 1;
                        if (world->getBlockId(k1, l1 - 1, i2) != Block::grass->blockID || world->isBlockNormalCube(k1, l1, i2))
                        {
                            broke = true;
                            break;
                        }
                    }
                    if (broke)
                    {
                        broke = false;
                        continue;
                    }
                    if (world->getBlockId(k1, l1, i2) != 0)
                    {
                        continue;
                    }
                    if (Item::itemRand.nextInt(10) != 0)
                    {
                        world->setBlockAndMetadataWithNotify(k1, l1, i2, Block::tallGrass->blockID, 1);
                    }
                    else if (Item::itemRand.nextInt(3) != 0)
                    {
                        world->setBlockWithNotify(k1, l1, i2, Block::plantYellow->blockID);
                    }
                    else
                    {
                        world->setBlockWithNotify(k1, l1, i2, Block::plantRed->blockID);
                    }
                }
            }
            return true;
        }
    }
    return false;
}

void ItemDye::useItemOnEntity(ItemStack* itemstack, EntityLiving* entityliving)
{
    if (dynamic_cast<EntitySheep*>(entityliving) != nullptr)
    {
        EntitySheep* entitysheep = (EntitySheep*)entityliving;
        int i = BlockCloth::getBlockFromDye(itemstack->getItemDamage());
        if (!entitysheep->getSheared() && entitysheep->getFleeceColor() != i)
        {
            entitysheep->setFleeceColor(i);
            itemstack->stackSize--;
        }
    }
}

} // namespace RevisionEngine
