#include "world/entity/monster/EntityPigZombie.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/phys/AxisAlignedBB.h"

#include <vector>

namespace RevisionEngine
{

EntityPigZombie::EntityPigZombie(World* world) : EntityZombie(world), angerLevel(0), randomSoundDelay(0), stunTime(0)
{
    stunTime = PocketContent::isPocketWorld(world) ? 60 : 0; // Pocket's PigZombie spawns stunned for three seconds (TicksPerSecond * 3).
    texture = "/mob/pigzombie.png";
    moveSpeed = PocketContent::isPocketWorld(world) ? 0.7f : 0.5f;
    attackStrength = 5;
    immuneToFire = true;
}

const std::string EntityPigZombie::getEntityString()
{
    return "PigZombie";
}

int EntityPigZombie::getMaxHealth()
{
    return 20;
}

int EntityPigZombie::getAttackTime() const
{
    return PocketContent::isPocketWorld(worldObj) ? 40 : 20;
}

void EntityPigZombie::onUpdate()
{
    if (stunTime > 0)
    {
        stunTime--;
    }
    if (!PocketContent::isPocketWorld(worldObj))
    {
        moveSpeed = entityToAttack == nullptr ? 0.5f : 0.95f;
    }
    if (randomSoundDelay > 0 && --randomSoundDelay == 0)
    {
        worldObj->playSoundAtEntity(this, "mob.zombiepig.zpigangry", getSoundVolume() * 2.0f, ((rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f) * 1.8f);
    }
    EntityZombie::onUpdate();
}

bool EntityPigZombie::getCanSpawnHere()
{
    return worldObj->difficultySetting > 0 && worldObj->checkIfAABBIsClear(boundingBox) && worldObj->getCollidingBoundingBoxes(this, boundingBox).size() == 0 && !worldObj->getIsAnyLiquid(boundingBox);
}

bool EntityPigZombie::attackEntityFrom(DamageSource* damagesource, int i)
{
    Entity* entity = damagesource->getEntity();
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        const double alertRadius = PocketContent::isPocketWorld(worldObj) ? 12.0 : 32.0;
        std::vector<Entity*> list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->expand(alertRadius, alertRadius, alertRadius));
        for (std::vector<Entity*>::iterator it = list.begin(); it != list.end(); ++it)
        {
            EntityPigZombie* entitypigzombie = dynamic_cast<EntityPigZombie*>(*it);
            if (entitypigzombie != nullptr && !entitypigzombie->isDead)
            {
                entitypigzombie->becomeAngryAt(entity);
            }
        }
        becomeAngryAt(entity);
    }
    return EntityZombie::attackEntityFrom(damagesource, i);
}

Entity* EntityPigZombie::findPlayerToAttack()
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        if (stunTime > 0)
        {
            return nullptr;
        }
        Entity* target = EntityZombie::findPlayerToAttack();
        if (angerLevel == 0)
        {
            return target != nullptr && target->getDistanceToEntity(this) < 5.0f ? target : nullptr;
        }
        return target;
    }
    if (angerLevel == 0)
    {
        return nullptr;
    }
    else
    {
        return EntityZombie::findPlayerToAttack();
    }
}

void EntityPigZombie::becomeAngryAt(Entity* entity)
{
    entityToAttack = entity;
    angerLevel = 400 + rand->nextInt(400);
    randomSoundDelay = rand->nextInt(40);
}

std::string EntityPigZombie::getLivingSound()
{
    return "mob.zombiepig.zpig";
}

std::string EntityPigZombie::getHurtSound()
{
    return "mob.zombiepig.zpighurt";
}

std::string EntityPigZombie::getDeathSound()
{
    return "mob.zombiepig.zpigdeath";
}

void EntityPigZombie::dropFewItems(bool, int i)
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        int j = rand->nextInt(2);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::ingotGold->shiftedIndex, 1);
        }
        return;
    }
    if (BetaContent::isBetaWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::porkCooked->shiftedIndex, 1);
        }
        return;
    }
    int j = rand->nextInt(2 + i);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::rottenFlesh->shiftedIndex, 1);
    }
    j = rand->nextInt(2 + i);
    for (int l = 0; l < j; l++)
    {
        dropItem(Item::goldNugget->shiftedIndex, 1);
    }
}

int EntityPigZombie::getDropItemId()
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        return 0;
    }
    return BetaContent::isBetaWorld(worldObj) ? Item::porkCooked->shiftedIndex : Item::rottenFlesh->shiftedIndex;
}

ItemStack* EntityPigZombie::getHeldItem()
{
    static ItemStack item(Item::swordGold, 1);
    return &item;
}

void EntityPigZombie::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityZombie::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setShort("Anger", static_cast<std::int16_t>(angerLevel));
}

void EntityPigZombie::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityZombie::readEntityFromNBT(nbttagcompound);
    angerLevel = nbttagcompound->getShort("Anger");
}

} // namespace RevisionEngine
