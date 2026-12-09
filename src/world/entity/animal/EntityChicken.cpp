#include "world/entity/animal/EntityChicken.h"

#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityChicken::EntityChicken(World* world) : EntityAnimal(world), field_753_a(false), field_752_b(0.0f), destPos(0.0f), prevDestPos(0.0f), field_756_e(0.0f), field_755_h(1.0f), timeUntilNextEgg(rand->nextInt(6000) + 6000)
{
    entityInit();
    texture = "/mob/chicken.png";
    setSize(0.3f, 0.7f);
    setEntityHealth(getMaxHealth());
}

const std::string EntityChicken::getEntityString()
{
    return "Chicken";
}

int EntityChicken::getMaxHealth()
{
    return 4;
}

bool EntityChicken::isWheat(ItemStack* itemstack)
{
    return itemstack != nullptr && itemstack->itemID == Item::seeds->shiftedIndex;
}

void EntityChicken::entityInit()
{
    EntityAnimal::entityInit();
}

void EntityChicken::onLivingUpdate()
{
    EntityAnimal::onLivingUpdate();
    field_756_e = field_752_b;
    prevDestPos = destPos;
    destPos += (float)((double)(onGround ? -1 : 4) * 0.29999999999999999);
    if (destPos < 0.0f)
    {
        destPos = 0.0f;
    }
    if (destPos > 1.0f)
    {
        destPos = 1.0f;
    }
    if (!onGround && field_755_h < 1.0f)
    {
        field_755_h = 1.0f;
    }
    field_755_h = static_cast<float>(field_755_h * 0.90000000000000002);
    if (!onGround && motionY < 0.0)
    {
        motionY *= 0.59999999999999998;
    }
    field_752_b += field_755_h * 2.0f;
    if (!isChild() && !worldObj->multiplayerWorld && --timeUntilNextEgg <= 0)
    {
        worldObj->playSoundAtEntity(this, "mob.chickenplop", 1.0f, (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        dropItem(Item::egg->shiftedIndex, 1);
        timeUntilNextEgg = rand->nextInt(6000) + 6000;
    }
}

void EntityChicken::fall(float)
{
}

void EntityChicken::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::writeEntityToNBT(nbttagcompound);
}

void EntityChicken::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::readEntityFromNBT(nbttagcompound);
}

std::string EntityChicken::getLivingSound()
{
    return "mob.chicken";
}

std::string EntityChicken::getHurtSound()
{
    return "mob.chickenhurt";
}

std::string EntityChicken::getDeathSound()
{
    return "mob.chickenhurt";
}

int EntityChicken::getDropItemId()
{
    return Item::feather->shiftedIndex;
}

void EntityChicken::dropFewItems(bool flag, int i)
{
    (void)flag;
    if (PocketContent::isPocketWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::feather->shiftedIndex, 1);
        }
        dropItem(Item::chickenRaw->shiftedIndex, 1);
        return;
    }
    if (BetaContent::isBetaWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::feather->shiftedIndex, 1);
        }
        return;
    }
    int j = rand->nextInt(3) + rand->nextInt(1 + i);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::feather->shiftedIndex, 1);
    }
    if (isBurning())
    {
        dropItem(Item::chickenCooked->shiftedIndex, 1);
    }
    else
    {
        dropItem(Item::chickenRaw->shiftedIndex, 1);
    }
}

EntityAnimal* EntityChicken::spawnBabyAnimal(EntityAnimal* entityanimal)
{
    (void)entityanimal;
    return new EntityChicken(worldObj);
}

} // namespace RevisionEngine

