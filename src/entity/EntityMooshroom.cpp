#include "entity/EntityMooshroom.h"

#include "block/Block.h"
#include "block/BlockFlower.h"
#include "entity/EntityCow.h"
#include "entity/EntityItem.h"
#include "entity/EntityPlayer.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemShears.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

EntityMooshroom::EntityMooshroom(World* world) : EntityCow(world)
{
    texture = "/mob/redcow.png";
    setSize(0.9f, 1.3f);
}

const std::string EntityMooshroom::getEntityString()
{
    return "MushroomCow";
}

bool EntityMooshroom::interact(EntityPlayer* entityplayer)
{
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack != nullptr && itemstack->itemID == Item::bowlEmpty->shiftedIndex && getDelay() >= 0)
    {
        entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, new ItemStack(Item::bowlSoup));
        return true;
    }
    if (itemstack != nullptr && itemstack->itemID == Item::shears->shiftedIndex && getDelay() >= 0)
    {
        setEntityDead();
        EntityCow* entitycow = new EntityCow(worldObj);
        entitycow->setLocationAndAngles(posX, posY, posZ, rotationYaw, rotationPitch);
        entitycow->setEntityHealth(getEntityHealth());
        entitycow->renderYawOffset = renderYawOffset;
        worldObj->spawnEntityInWorld(entitycow);
        worldObj->spawnParticle("largeexplode", posX, posY + static_cast<double>(height / 2.0f), posZ, 0.0, 0.0, 0.0);
        for (int i = 0; i < 5; i++)
        {
            worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY + static_cast<double>(height), posZ, new ItemStack(static_cast<Block*>(Block::mushroomRed))));
        }
        return true;
    }
    return EntityCow::interact(entityplayer);
}

EntityAnimal* EntityMooshroom::spawnBabyAnimal(EntityAnimal* mate)
{
    (void)mate;
    return new EntityMooshroom(worldObj);
}

} // namespace RevisionEngine

