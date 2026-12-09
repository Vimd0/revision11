#include "world/level/block/BlockDispenser.h"

#include "world/level/block/Block.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/projectile/EntityEgg.h"
#include "world/entity/projectile/EntityExpBottle.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityList.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/entity/projectile/EntitySmallFireball.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityDispenser.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockDispenser::BlockDispenser(int i) : BlockContainer(i, Material::rock)
{
    dispenserRandom = new RevisionEngine::util::Random();
    blockIndexInTexture = 45;
}

int BlockDispenser::tickRate()
{
    return 4;
}

bool BlockDispenser::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    TileEntityDispenser* te = static_cast<TileEntityDispenser*>(world->getBlockTileEntity(i, j, k));
    if (te != nullptr)
    {
        entityplayer->displayGUIDispenser(te);
    }
    return true;
}

TileEntity* BlockDispenser::getBlockEntity()
{
    return new TileEntityDispenser();
}

int BlockDispenser::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::dispenser->blockID;
}

void BlockDispenser::onBlockAdded(World* world, int i, int j, int k)
{
    BlockContainer::onBlockAdded(world, i, j, k);
    setDispenserDefaultDirection(world, i, j, k);
}

void BlockDispenser::setDispenserDefaultDirection(World* world, int i, int j, int k)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    char byte0 = 3;
    if (Block::opaqueCubeLookup[l] && !Block::opaqueCubeLookup[i1])
    {
        byte0 = 3;
    }
    if (Block::opaqueCubeLookup[i1] && !Block::opaqueCubeLookup[l])
    {
        byte0 = 2;
    }
    if (Block::opaqueCubeLookup[j1] && !Block::opaqueCubeLookup[k1])
    {
        byte0 = 5;
    }
    if (Block::opaqueCubeLookup[k1] && !Block::opaqueCubeLookup[j1])
    {
        byte0 = 4;
    }
    world->setBlockMetadataWithNotify(i, j, k, byte0);
}

int BlockDispenser::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    if (l == 1)
    {
        return blockIndexInTexture + 17;
    }
    if (l == 0)
    {
        return blockIndexInTexture + 17;
    }
    int i1 = iblockaccess->getBlockMetadata(i, j, k);
    if (l != i1)
    {
        return blockIndexInTexture;
    }
    else
    {
        return blockIndexInTexture + 1;
    }
}

int BlockDispenser::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture + 17;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 17;
    }
    if (i == 3)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

void BlockDispenser::dispenseItem(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    int l = world->getBlockMetadata(i, j, k);
    int i1 = 0;
    int j1 = 0;
    if (l == 3)
    {
        j1 = 1;
    }
    else if (l == 2)
    {
        j1 = -1;
    }
    else if (l == 5)
    {
        i1 = 1;
    }
    else
    {
        i1 = -1;
    }
    TileEntityDispenser* tileentitydispenser = static_cast<TileEntityDispenser*>(world->getBlockTileEntity(i, j, k));
    if (tileentitydispenser != nullptr)
    {
        ItemStack* itemstack = tileentitydispenser->getRandomStackFromInventory();
        double d = (double)i + (double)i1 * 0.6 + 0.5;
        double d1 = (double)j + 0.5;
        double d2 = (double)k + (double)j1 * 0.6 + 0.5;
        if (itemstack == nullptr)
        {
            world->playAuxSFX(1001, i, j, k, 0);
        }
        else
        {
            if (itemstack->itemID == Item::arrow->shiftedIndex)
            {
                EntityArrow* entityarrow = new EntityArrow(world, d, d1, d2, 0.0, 0.0, 0.0);
                entityarrow->setArrowHeading(i1, 0.10000000149011612, j1, 1.1f, 6.0f);
                entityarrow->doesArrowBelongToPlayer = true;
                world->spawnEntityInWorld(entityarrow);
                world->playAuxSFX(1002, i, j, k, 0);
            }
            else if (itemstack->itemID == Item::egg->shiftedIndex)
            {
                EntityEgg* entityegg = new EntityEgg(world, d, d1, d2);
                entityegg->setThrowableHeading(i1, 0.10000000149011612, j1, 1.1f, 6.0f);
                world->spawnEntityInWorld(entityegg);
                world->playAuxSFX(1002, i, j, k, 0);
            }
            else if (itemstack->itemID == Item::snowball->shiftedIndex)
            {
                EntitySnowball* entitysnowball = new EntitySnowball(world, d, d1, d2);
                entitysnowball->setThrowableHeading(i1, 0.10000000149011612, j1, 1.1f, 6.0f);
                world->spawnEntityInWorld(entitysnowball);
                world->playAuxSFX(1002, i, j, k, 0);
            }
            else if (itemstack->itemID == Item::potion->shiftedIndex && ItemPotion::isSplash(itemstack->getItemDamage()))
            {
                EntityPotion* entitypotion = new EntityPotion(world, d, d1, d2, itemstack->getItemDamage());
                entitypotion->setThrowableHeading(i1, 0.10000000149011612, j1, 1.375f, 3.0f);
                world->spawnEntityInWorld(entitypotion);
                world->playAuxSFX(1002, i, j, k, 0);
            }
            else if (itemstack->itemID == Item::fireballCharge->shiftedIndex)
            {
                // Java 1.5.2 DispenserBehaviorFireball: small fireball with
                // gaussian inaccuracy, ghast-fireball sound.
                double d4 = d + static_cast<double>(i1) * 0.3;
                double d5 = d1 + static_cast<double>(j1) * 0.3;
                double d6 = d2 + static_cast<double>(j1) * 0.3;
                EntitySmallFireball* entitysmallfireball = new EntitySmallFireball(world, d4, d5, d6, random.nextGaussian() * 0.05 + i1, random.nextGaussian() * 0.05, random.nextGaussian() * 0.05 + j1);
                world->spawnEntityInWorld(entitysmallfireball);
                world->playAuxSFX(1009, i, j, k, 0);
                itemstack->stackSize--;
            }
            else if (itemstack->itemID == Item::expBottle->shiftedIndex)
            {
                // Java 1.5.2 DispenserBehaviorExperience.
                EntityExpBottle* entityexpbottle = new EntityExpBottle(world, d, d1, d2);
                entityexpbottle->setThrowableHeading(i1, 0.10000000149011612, j1, 1.375f, 3.0f);
                world->spawnEntityInWorld(entityexpbottle);
                world->playAuxSFX(1002, i, j, k, 0);
                itemstack->stackSize--;
            }
            else if (itemstack->itemID == Item::field_44019_bC->shiftedIndex)
            {
                Entity* entity = EntityList::createEntity(itemstack->getItemDamage(), world);
                if (entity != nullptr)
                {
                    // One full block along the facing unit vector, then centred
                    // in that block (the +0.5). A half-block offset left the mob
                    // inside the dispenser whenever it faced -X/-Z.
                    entity->setLocationAndAngles(static_cast<double>(i) + static_cast<double>(i1) + 0.5, static_cast<double>(j) + 0.2, static_cast<double>(k) + static_cast<double>(j1) + 0.5, 0.0f, 0.0f);
                    world->spawnEntityInWorld(entity);
                }
                world->playAuxSFX(1002, i, j, k, 0);
                itemstack->stackSize--;
            }
            else
            {
                EntityItem* entityitem = new EntityItem(world, d, d1 - 0.3, d2, itemstack);
                double d3 = random.nextDouble() * 0.1 + 0.2;
                entityitem->motionX = (double)i1 * d3;
                entityitem->motionY = 0.20000000298023224;
                entityitem->motionZ = (double)j1 * d3;
                entityitem->motionX += random.nextGaussian() * 0.0074999998323619366 * 6.0;
                entityitem->motionY += random.nextGaussian() * 0.0074999998323619366 * 6.0;
                entityitem->motionZ += random.nextGaussian() * 0.0074999998323619366 * 6.0;
                world->spawnEntityInWorld(entityitem);
                world->playAuxSFX(1000, i, j, k, 0);
            }
            world->playAuxSFX(2000, i, j, k, i1 + 1 + (j1 + 1) * 3);
        }
    }
}

void BlockDispenser::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (l > 0 && Block::blocksList[l]->canProvidePower())
    {
        bool flag = world->isBlockIndirectlyGettingPowered(i, j, k) || world->isBlockIndirectlyGettingPowered(i, j + 1, k);
        if (flag)
        {
            world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
        }
    }
}

void BlockDispenser::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (!world->multiplayerWorld && (world->isBlockIndirectlyGettingPowered(i, j, k) || world->isBlockIndirectlyGettingPowered(i, j + 1, k)))
    {
        dispenseItem(world, i, j, k, random);
    }
}

void BlockDispenser::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3;
    if (l == 0)
    {
        world->setBlockMetadataWithNotify(i, j, k, 2);
    }
    if (l == 1)
    {
        world->setBlockMetadataWithNotify(i, j, k, 5);
    }
    if (l == 2)
    {
        world->setBlockMetadataWithNotify(i, j, k, 3);
    }
    if (l == 3)
    {
        world->setBlockMetadataWithNotify(i, j, k, 4);
    }
}

void BlockDispenser::onBlockRemoval(World* world, int i, int j, int k)
{
    TileEntityDispenser* tileentitydispenser = static_cast<TileEntityDispenser*>(world->getBlockTileEntity(i, j, k));
    if (tileentitydispenser != nullptr)
    {
        for (int l = 0; l < tileentitydispenser->getSizeInventory(); l++)
        {
            ItemStack* itemstack = tileentitydispenser->getStackInSlot(l);
            if (itemstack == nullptr)
            {
                continue;
            }
            float f = dispenserRandom->nextFloat() * 0.8f + 0.1f;
            float f1 = dispenserRandom->nextFloat() * 0.8f + 0.1f;
            float f2 = dispenserRandom->nextFloat() * 0.8f + 0.1f;
            do
            {
                if (itemstack->stackSize <= 0)
                {
                    break;
                }
                int i1 = dispenserRandom->nextInt(21) + 10;
                if (i1 > itemstack->stackSize)
                {
                    i1 = itemstack->stackSize;
                }
                itemstack->stackSize -= i1;
                EntityItem* entityitem = new EntityItem(world, (float)i + f, (float)j + f1, (float)k + f2, new ItemStack(itemstack->itemID, i1, itemstack->getItemDamage()));
                float f3 = 0.05f;
                entityitem->motionX = (float)dispenserRandom->nextGaussian() * f3;
                entityitem->motionY = (float)dispenserRandom->nextGaussian() * f3 + 0.2f;
                entityitem->motionZ = (float)dispenserRandom->nextGaussian() * f3;
                world->spawnEntityInWorld(entityitem);
            } while (true);
        }
    }
    BlockContainer::onBlockRemoval(world, i, j, k);
}

} // namespace RevisionEngine
