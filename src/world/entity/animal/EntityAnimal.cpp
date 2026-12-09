#include "world/entity/animal/EntityAnimal.h"

#include "world/level/block/Block.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EntityXPOrb.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>
#include <typeinfo>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityAnimal::EntityAnimal(World* world) : EntityCreature(world), inLove(0), breeding(0)
{
}

void EntityAnimal::entityInit()
{
    EntityCreature::entityInit();
    dataWatcher->addObject(12, static_cast<std::int32_t>(0));
}

int EntityAnimal::getDelay()
{
    return dataWatcher->getWatchableObjectInt(12);
}

void EntityAnimal::setDelay(int i)
{
    // Beta worlds have no baby animals. Clamp negative ages here so natural
    // spawning, spawn eggs, breeding and NBT loading all produce adults.
    if (i < 0 && BetaContent::isBetaWorld(worldObj))
    {
        i = 0;
    }
    dataWatcher->updateObject(12, static_cast<std::int32_t>(i));
}

int EntityAnimal::getInLove()
{
    return inLove;
}

bool EntityAnimal::canMateWith(EntityAnimal* entityanimal)
{
    if (entityanimal == nullptr || entityanimal == this)
    {
        return false;
    }
    if (typeid(*entityanimal) != typeid(*this))
    {
        return false;
    }
    return inLove > 0 && entityanimal->inLove > 0;
}

void EntityAnimal::onLivingUpdate()
{
    EntityCreature::onLivingUpdate();
    int i = getDelay();
    if (i < 0)
    {
        i++;
        setDelay(i);
    }
    else if (i > 0)
    {
        i--;
        setDelay(i);
    }
    if (inLove > 0)
    {
        inLove--;
        if (inLove % 10 == 0)
        {
            double d = rand->nextGaussian() * 0.02;
            double d1 = rand->nextGaussian() * 0.02;
            double d2 = rand->nextGaussian() * 0.02;
            worldObj->spawnParticle("heart", (posX + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), posY + 0.5 + static_cast<double>(rand->nextFloat() * height), (posZ + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), d, d1, d2);
        }
    }
    else
    {
        breeding = 0;
    }
}

void EntityAnimal::attackEntity(Entity* entity, float f)
{
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        if (f < 3.0f)
        {
            double d = entity->posX - posX;
            double d1 = entity->posZ - posZ;
            rotationYaw = static_cast<float>((std::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
            hasAttacked = true;
        }
        EntityPlayer* entityplayer = static_cast<EntityPlayer*>(entity);
        if (entityplayer->getCurrentEquippedItem() == nullptr || !isWheat(entityplayer->getCurrentEquippedItem()))
        {
            entityToAttack = nullptr;
        }
    }
    else if (dynamic_cast<EntityAnimal*>(entity) != nullptr)
    {
        EntityAnimal* entityanimal = static_cast<EntityAnimal*>(entity);
        if (getDelay() > 0 && entityanimal->getDelay() < 0)
        {
            if (static_cast<double>(f) < 2.5)
            {
                hasAttacked = true;
            }
        }
        else if (canMateWith(entityanimal))
        {
            if (entityanimal->entityToAttack == nullptr)
            {
                entityanimal->entityToAttack = this;
            }
            if (entityanimal->entityToAttack == this && static_cast<double>(f) < 3.5)
            {
                entityanimal->inLove++;
                inLove++;
                breeding++;
                if (breeding % 4 == 0)
                {
                    worldObj->spawnParticle("heart", (posX + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), posY + 0.5 + static_cast<double>(rand->nextFloat() * height), (posZ + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), 0.0, 0.0, 0.0);
                }
                if (breeding == 60)
                {
                    procreate(entityanimal);
                }
            }
            else
            {
                breeding = 0;
            }
        }
        else
        {
            breeding = 0;
            entityToAttack = nullptr;
        }
    }
}

void EntityAnimal::procreate(EntityAnimal* entityanimal)
{
    if (BetaContent::isBetaWorld(worldObj))
    {
        inLove = 0;
        breeding = 0;
        entityToAttack = nullptr;
        if (entityanimal != nullptr)
        {
            entityanimal->inLove = 0;
            entityanimal->breeding = 0;
            entityanimal->entityToAttack = nullptr;
        }
        return;
    }
    EntityAnimal* entityanimal1 = spawnBabyAnimal(entityanimal);
    if (entityanimal1 != nullptr)
    {
        setDelay(6000);
        entityanimal->setDelay(6000);
        inLove = 0;
        breeding = 0;
        entityToAttack = nullptr;
        entityanimal->entityToAttack = nullptr;
        entityanimal->breeding = 0;
        entityanimal->inLove = 0;
        entityanimal1->setDelay(-24000);
        entityanimal1->setLocationAndAngles(posX, posY, posZ, rotationYaw, rotationPitch);
        for (int i = 0; i < 7; i++)
        {
            double d = rand->nextGaussian() * 0.02;
            double d1 = rand->nextGaussian() * 0.02;
            double d2 = rand->nextGaussian() * 0.02;
            worldObj->spawnParticle("heart", (posX + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), posY + 0.5 + static_cast<double>(rand->nextFloat() * height), (posZ + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), d, d1, d2);
        }
        worldObj->spawnEntityInWorld(entityanimal1);
        // Breeding pays out 1-7 XP at the parent. Beta 1.7.3 predates XP.
        // Drawn last so the orb value comes after every particle rand.
        if (!BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj))
        {
            worldObj->spawnEntityInWorld(new EntityXPOrb(worldObj, posX, posY, posZ, rand->nextInt(7) + 1));
        }
    }
}

void EntityAnimal::attackBlockedEntity(Entity* entity, float f)
{
    (void)entity;
    (void)f;
}

bool EntityAnimal::attackEntityFrom(DamageSource* damagesource, int i)
{
    // Beta animals never enter the panic/flee state,
    // and being hurt does not cancel their in-love state.
    if (!BetaContent::isBetaWorld(worldObj))
    {
        fleeingTick = 60;
        entityToAttack = nullptr;
        inLove = 0;
    }
    return EntityCreature::attackEntityFrom(damagesource, i);
}

float EntityAnimal::getBlockPathWeight(int i, int j, int k)
{
    if (worldObj->getBlockId(i, j - 1, k) == ((Block*)Block::grass)->blockID)
    {
        return 10.0f;
    }
    return worldObj->getLightBrightness(i, j, k) - 0.5f;
}

void EntityAnimal::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setInteger("Age", getDelay());
    nbttagcompound->setInteger("InLove", inLove);
}

void EntityAnimal::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::readEntityFromNBT(nbttagcompound);
    setDelay(nbttagcompound->getInteger("Age"));
    inLove = BetaContent::isBetaWorld(worldObj) ? 0 : nbttagcompound->getInteger("InLove");
}

Entity* EntityAnimal::findPlayerToAttack()
{
    if (fleeingTick > 0)
    {
        return nullptr;
    }
    float f = 8.0f;
    if (inLove > 0)
    {
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityAnimal>(boundingBox->expand(f, f, f));
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            EntityAnimal* entityanimal = static_cast<EntityAnimal*>(list[i]);
            if (canMateWith(entityanimal))
            {
                return entityanimal;
            }
        }
    }
    else if (getDelay() == 0 && !BetaContent::isBetaWorld(worldObj))
    {
        std::vector<Entity*>& list1 = worldObj->getEntitiesWithinAABB<EntityPlayer>(boundingBox->expand(f, f, f));
        for (int j = 0; j < static_cast<int>(list1.size()); j++)
        {
            EntityPlayer* entityplayer = static_cast<EntityPlayer*>(list1[j]);
            if (entityplayer->getCurrentEquippedItem() != nullptr && isWheat(entityplayer->getCurrentEquippedItem()))
            {
                return entityplayer;
            }
        }
    }
    else if (getDelay() > 0)
    {
        std::vector<Entity*>& list2 = worldObj->getEntitiesWithinAABB<EntityAnimal>(boundingBox->expand(f, f, f));
        for (int k = 0; k < static_cast<int>(list2.size()); k++)
        {
            EntityAnimal* entityanimal1 = static_cast<EntityAnimal*>(list2[k]);
            if (entityanimal1 != this && entityanimal1->getDelay() < 0 && typeid(*entityanimal1) == typeid(*this))
            {
                return entityanimal1;
            }
        }
    }
    return nullptr;
}

bool EntityAnimal::getCanSpawnHere()
{
    int i = MathHelper::floor_double(posX);
    int j = MathHelper::floor_double(boundingBox->minY);
    int k = MathHelper::floor_double(posZ);
    return worldObj->getBlockId(i, j - 1, k) == ((Block*)Block::grass)->blockID && worldObj->getFullBlockLightValue(i, j, k) > 8 && EntityCreature::getCanSpawnHere();
}

int EntityAnimal::getTalkInterval()
{
    return 120;
}

bool EntityAnimal::canDespawn()
{
    return false;
}

int EntityAnimal::getExperiencePoints(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return 1 + worldObj->rand->nextInt(3);
}

bool EntityAnimal::isWheat(ItemStack* itemstack)
{
    return itemstack->itemID == Item::wheat->shiftedIndex;
}

bool EntityAnimal::interact(EntityPlayer* entityplayer)
{
    // Beta animals cannot be fed or put into love mode. Wolves handle their
    // own meat healing in EntityWolf::interact before calling this base path.
    if (BetaContent::isBetaWorld(worldObj))
    {
        return false;
    }
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack != nullptr && isWheat(itemstack) && getDelay() == 0)
    {
        // Java 1.5.2 EntityAnimal.java:329 -- the wheat is only consumed
        // outside creative mode, but the animal still enters love mode.
        if (!entityplayer->capabilities->depleteBuckets)
        {
            itemstack->stackSize--;
            if (itemstack->stackSize <= 0)
            {
                entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
            }
        }
        inLove = 600;
        entityToAttack = nullptr;
        for (int i = 0; i < 7; i++)
        {
            double d = rand->nextGaussian() * 0.02;
            double d1 = rand->nextGaussian() * 0.02;
            double d2 = rand->nextGaussian() * 0.02;
            worldObj->spawnParticle("heart", (posX + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), posY + 0.5 + static_cast<double>(rand->nextFloat() * height), (posZ + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), d, d1, d2);
        }
        return true;
    }
    return Entity::interact(entityplayer);
}

bool EntityAnimal::isChild()
{
    return getDelay() < 0;
}

} // namespace RevisionEngine
