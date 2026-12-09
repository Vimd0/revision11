#include "world/entity/animal/EntityCow.h"

#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

EntityCow::EntityCow(World* world) : EntityAnimal(world)
{
    entityInit();
    texture = "/mob/cow.png";
    setSize(0.9f, 1.3f);
    experienceValue = 3;
    setEntityHealth(getMaxHealth());
}

const std::string EntityCow::getEntityString()
{
    return "Cow";
}

void EntityCow::entityInit()
{
    EntityAnimal::entityInit();
}

int EntityCow::getMaxHealth()
{
    return 10;
}

bool EntityCow::interact(EntityPlayer* entityplayer)
{
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack != nullptr && itemstack->itemID == Item::bucketEmpty->shiftedIndex)
    {
        if (!worldObj->multiplayerWorld)
        {
            if (itemstack->stackSize == 1)
            {
                entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, new ItemStack(Item::bucketMilk));
            }
            else if (!entityplayer->inventory->addItemStackToInventory(new ItemStack(Item::bucketMilk)))
            {
                return EntityAnimal::interact(entityplayer);
            }
            else
            {
                entityplayer->inventory->decrStackSize(entityplayer->inventory->currentItem, 1);
            }
            worldObj->playSoundAtEntity(this, "mob.cow", 1.0f, 1.0f);
        }
        return true;
    }
    return EntityAnimal::interact(entityplayer);
}

std::string EntityCow::getLivingSound()
{
    return "mob.cow";
}

std::string EntityCow::getHurtSound()
{
    return "mob.cowhurt";
}

std::string EntityCow::getDeathSound()
{
    return "mob.cowhurt";
}

float EntityCow::getSoundVolume()
{
    return 0.4f;
}

void EntityCow::dropFewItems(bool, int i)
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::leather->shiftedIndex, 1);
        }
        j = rand->nextInt(3) + 1;
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::beefRaw->shiftedIndex, 1);
        }
        return;
    }
    if (BetaContent::isBetaWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::leather->shiftedIndex, 1);
        }
        return;
    }
    int j = rand->nextInt(3) + rand->nextInt(1 + i);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::leather->shiftedIndex, 1);
    }
    int j2 = rand->nextInt(3) + 1 + rand->nextInt(1 + i);
    for (int l = 0; l < j2; l++)
    {
        if (isBurning())
        {
            dropItem(Item::beefCooked->shiftedIndex, 1);
        }
        else
        {
            dropItem(Item::beefRaw->shiftedIndex, 1);
        }
    }
}

int EntityCow::getExperiencePoints(EntityPlayer*)
{
    return 3;
}

EntityAnimal* EntityCow::spawnBabyAnimal(EntityAnimal* mate)
{
    (void)mate;
    return new EntityCow(worldObj);
}

} // namespace RevisionEngine
