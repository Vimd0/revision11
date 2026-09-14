#include "entity/EntityItem.h"

#include "nbt/NBTTagCompound.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "block/Block.h"
#include "entity/DamageSource.h"
#include "entity/Entity.h"
#include "entity/EntityPlayer.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "world/World.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

EntityItem::EntityItem(World* world, double d, double d1, double d2, ItemStack* itemstack) : Entity(world)
{
    age = 0;
    health = 5;
    field_804_d = (float)(rand->nextDouble() * 3.1415926535897931 * 2.0);
    setSize(0.25f, 0.25f);
    yOffset = height / 2.0f;
    setPosition(d, d1, d2);
    item = itemstack;
    rotationYaw = (float)(rand->nextDouble() * 360.0);
    motionX = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612);
    motionY = 0.20000000298023224;
    motionZ = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612);
    delayBeforeCanPickup = 0;
    field_803_e = 0;
}

EntityItem::EntityItem(World* world) : Entity(world)
{
    age = 0;
    health = 5;
    field_804_d = (float)(rand->nextDouble() * 3.1415926535897931 * 2.0);
    setSize(0.25f, 0.25f);
    yOffset = height / 2.0f;
    delayBeforeCanPickup = 0;
    field_803_e = 0;
}

const std::string EntityItem::getEntityString()
{
    return "Item";
}

void EntityItem::onUpdate()
{
    Entity::onUpdate();
    if (delayBeforeCanPickup > 0)
    {
        delayBeforeCanPickup--;
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    motionY -= 0.039999999105930328;
    if (worldObj->getBlockMaterial(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ)) == Material::lava)
    {
        motionY = 0.20000000298023224;
        motionX = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
        motionZ = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
        worldObj->playSoundAtEntity(this, "random.fizz", 0.4f, 2.0f + rand->nextFloat() * 0.4f);
    }
    pushOutOfBlocks(posX, (boundingBox->minY + boundingBox->maxY) / 2.0, posZ);
    moveEntity(motionX, motionY, motionZ);
    float f = 0.98f;
    if (onGround)
    {
        f = 0.5880001f;
        int i = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(boundingBox->minY) - 1, RevisionEngine::util::MathHelper::floor_double(posZ));
        if (i > 0)
        {
            f = Block::blocksList[i]->slipperiness * 0.98f;
        }
    }
    motionX *= f;
    motionY *= 0.98000001907348633;
    motionZ *= f;
    if (onGround)
    {
        motionY *= -0.5;
    }
    field_803_e++;
    age++;
    if (age >= 6000)
    {
        setEntityDead();
    }
}

bool EntityItem::handleWaterMovement()
{
    return worldObj->handleMaterialAcceleration(boundingBox, Material::water, this);
}

void EntityItem::dealFireDamage(int i)
{
    attackEntityFrom(DamageSource::inFire, i);
}

bool EntityItem::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)damagesource;
    setBeenAttacked();
    health -= i;
    if (health <= 0)
    {
        setEntityDead();
    }
    return false;
}

void EntityItem::writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("Health", static_cast<std::int16_t>(static_cast<std::int8_t>(health)));
    nbttagcompound->setShort("Age", static_cast<std::int16_t>(age));
    nbttagcompound->setCompoundTag("Item", item->writeToNBT(new RevisionEngine::nbt::NBTTagCompound()));
}

void EntityItem::readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    health = nbttagcompound->getShort("Health") & 0xff;
    age = nbttagcompound->getShort("Age");
    RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = nbttagcompound->getCompoundTag("Item");
    item = ItemStack::loadItemStackFromNBT(nbttagcompound1);
    if (item == nullptr)
    {
        setEntityDead();
    }
}

bool EntityItem::canTriggerWalking()
{
    return false;
}

void EntityItem::entityInit()
{
}

void EntityItem::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    int i = item->stackSize;
    if (delayBeforeCanPickup == 0 && entityplayer->inventory->addItemStackToInventory(item))
    {
        if (item->itemID == Block::wood->blockID)
        {
            entityplayer->triggerAchievement(AchievementList::mineWood);
        }
        if (item->itemID == Item::leather->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::killCow);
        }
        if (item->itemID == Item::diamond->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::diamonds);
        }
        if (item->itemID == Item::blazeRod->shiftedIndex)
        {
            entityplayer->triggerAchievement(AchievementList::blazeRod);
        }
        worldObj->playSoundAtEntity(this, "random.pop", 0.2f, ((rand->nextFloat() - rand->nextFloat()) * 0.7f + 1.0f) * 2.0f);
        entityplayer->onItemPickup(this, i);
        if (item->stackSize <= 0)
        {
            setEntityDead();
        }
    }
}

} // namespace RevisionEngine
