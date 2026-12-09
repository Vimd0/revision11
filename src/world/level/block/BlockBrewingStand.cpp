#include "world/level/block/BlockBrewingStand.h"

#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockBrewingStand::BlockBrewingStand(int i) : BlockContainer(i, Material::iron)
{
    field_40214_a = new RevisionEngine::util::Random();
    blockIndexInTexture = 157;
}

bool BlockBrewingStand::isOpaqueCube()
{
    return false;
}

int BlockBrewingStand::getRenderType()
{
    return 25;
}

bool BlockBrewingStand::renderAsNormalBlock()
{
    return false;
}

void BlockBrewingStand::setBlockBoundsForItemRender()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f);
}

void BlockBrewingStand::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    setBlockBounds(0.4375f, 0.0f, 0.4375f, 0.5625f, 0.875f, 0.5625f);
    BlockContainer::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    setBlockBoundsForItemRender();
    BlockContainer::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
}

void BlockBrewingStand::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    double d = (float)i + 0.4f + random.nextFloat() * 0.2f;
    double d1 = (float)j + 0.7f + random.nextFloat() * 0.3f;
    double d2 = (float)k + 0.4f + random.nextFloat() * 0.2f;
    world->spawnParticle("smoke", d, d1, d2, 0.0, 0.0, 0.0);
}

void BlockBrewingStand::onBlockRemoval(World* world, int i, int j, int k)
{
    TileEntity* tileentity = world->getBlockTileEntity(i, j, k);
    TileEntityBrewingStand* tileentitybrewingstand = dynamic_cast<TileEntityBrewingStand*>(tileentity);
    if (tileentitybrewingstand != nullptr)
    {
        for (int l = 0; l < tileentitybrewingstand->getSizeInventory(); l++)
        {
            ItemStack* itemstack = tileentitybrewingstand->getStackInSlot(l);
            if (itemstack == nullptr)
            {
                continue;
            }
            float f = field_40214_a->nextFloat() * 0.8f + 0.1f;
            float f1 = field_40214_a->nextFloat() * 0.8f + 0.1f;
            float f2 = field_40214_a->nextFloat() * 0.8f + 0.1f;
            while (itemstack->stackSize > 0)
            {
                int i1 = field_40214_a->nextInt(21) + 10;
                if (i1 > itemstack->stackSize)
                {
                    i1 = itemstack->stackSize;
                }
                itemstack->stackSize -= i1;
                EntityItem* entityitem = new EntityItem(world, (float)i + f, (float)j + f1, (float)k + f2, new ItemStack(itemstack->itemID, i1, itemstack->getItemDamage()));
                float f3 = 0.05f;
                entityitem->motionX = (float)field_40214_a->nextGaussian() * f3;
                entityitem->motionY = (float)field_40214_a->nextGaussian() * f3 + 0.2f;
                entityitem->motionZ = (float)field_40214_a->nextGaussian() * f3;
                world->spawnEntityInWorld(entityitem);
            }
        }
    }
    BlockContainer::onBlockRemoval(world, i, j, k);
}

bool BlockBrewingStand::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    TileEntityBrewingStand* te = static_cast<TileEntityBrewingStand*>(world->getBlockTileEntity(i, j, k));
    if (te != nullptr)
    {
        entityplayer->displayGUIBrewingStand(te);
    }
    return true;
}

TileEntity* BlockBrewingStand::getBlockEntity()
{
    return new TileEntityBrewingStand();
}

int BlockBrewingStand::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::brewingStand->shiftedIndex;
}

} // namespace RevisionEngine
