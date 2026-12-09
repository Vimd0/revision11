#include "world/entity/EntityMob.h"

#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/EnumSkyBlock.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityMob::EntityMob(World* world) : EntityCreature(world)
{
    attackStrength = 2;
    experienceValue = 5;
}

void EntityMob::onLivingUpdate()
{
    float f = getEntityBrightness(1.0f);
    if (f > 0.5f)
    {
        entityAge += 2;
    }
    EntityLiving::onLivingUpdate();
}

void EntityMob::onUpdate()
{
    EntityLiving::onUpdate();
    if (!worldObj->multiplayerWorld && worldObj->difficultySetting == 0)
    {
        setEntityDead();
    }
}

Entity* EntityMob::findPlayerToAttack()
{
    EntityPlayer* entityplayer = worldObj->getClosestVulnerablePlayerToEntity(this, 16.0);
    if (entityplayer != nullptr && canEntityBeSeen(entityplayer))
    {
        return entityplayer;
    }
    else
    {
        return nullptr;
    }
}

bool EntityMob::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (EntityLiving::attackEntityFrom(damagesource, i))
    {
        Entity* entity = damagesource->getEntity();
        if (riddenByEntity == entity || ridingEntity == entity)
        {
            return true;
        }
        if (entity != this)
        {
            entityToAttack = entity;
            field_46020_bQ = dynamic_cast<EntityLiving*>(entity);
        }
        return true;
    }
    else
    {
        return false;
    }
}

bool EntityMob::attackEntityAsMob(Entity* entity)
{
    // Pocket starts an arm swing on a hit; the active rendering pipeline
    // decides whether it runs for six or eight ticks.
    swing();
    int i = attackStrength;
    if (isPotionActive(Potion::damageBoost))
    {
        i += 3 << getActivePotionEffect(Potion::damageBoost)->getAmplifier();
    }
    if (isPotionActive(Potion::weakness))
    {
        i -= 2 << getActivePotionEffect(Potion::weakness)->getAmplifier();
    }
    return entity->attackEntityFrom(DamageSource::causeMobDamage(this), i);
}

void EntityMob::attackEntity(Entity* entity, float f)
{
    if (attackTime <= 0 && f < 2.0f && entity->boundingBox->maxY > boundingBox->minY && entity->boundingBox->minY < boundingBox->maxY)
    {
        attackTime = getAttackTime();
        attackEntityAsMob(entity);
    }
}

int EntityMob::getAttackTime() const
{
    return 20;
}

float EntityMob::getBlockPathWeight(int i, int j, int k)
{
    return 0.5f - worldObj->getLightBrightness(i, j, k);
}

void EntityMob::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::writeEntityToNBT(nbttagcompound);
}

void EntityMob::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::readEntityFromNBT(nbttagcompound);
}

bool EntityMob::func_40147_Y()
{
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY);
    int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->getSavedLightValue(EnumSkyBlock::Sky, i, j, k) > rand->nextInt(32))
    {
        return false;
    }
    int l = worldObj->getBlockLightValue(i, j, k);
    if (worldObj->getIsThundering())
    {
        int i1 = worldObj->skylightSubtracted;
        worldObj->skylightSubtracted = 10;
        l = worldObj->getBlockLightValue(i, j, k);
        worldObj->skylightSubtracted = i1;
    }
    return l <= rand->nextInt(8);
}

bool EntityMob::getCanSpawnHere()
{
    return func_40147_Y() && EntityCreature::getCanSpawnHere();
}

} // namespace RevisionEngine
