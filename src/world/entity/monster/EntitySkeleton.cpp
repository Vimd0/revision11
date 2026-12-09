#include "world/entity/monster/EntitySkeleton.h"

#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySkeleton::EntitySkeleton(World* world) : EntityMob(world)
{
    entityInit();
    texture = "/mob/skeleton.png";
    setSize(0.6f, 1.8f);
    setEntityHealth(getMaxHealth());
}

const std::string EntitySkeleton::getEntityString()
{
    return "Skeleton";
}

void EntitySkeleton::entityInit()
{
    EntityLiving::entityInit();
}

int EntitySkeleton::getMaxHealth()
{
    return 20;
}

std::string EntitySkeleton::getLivingSound()
{
    return "mob.skeleton";
}

std::string EntitySkeleton::getHurtSound()
{
    return "mob.skeletonhurt";
}

std::string EntitySkeleton::getDeathSound()
{
    return "mob.skeletondeath";
}

void EntitySkeleton::attackEntity(Entity* entity, float f)
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        // Pocket skeleton: a full-power arrow with a 1.6 launch speed,
        // 32 spread, a horizontal-distance lob and a three-second cadence.
        if (f < 10.0f)
        {
            double d = entity->posX - posX;
            double d1 = entity->posZ - posZ;
            if (attackTime == 0)
            {
                EntityArrow* entityarrow = new EntityArrow(worldObj, this, 1.0f);
                double d2 = (entity->posY + (double)entity->getEyeHeight()) - 0.69999998807907104 - entityarrow->posY;
                float f1 = MathHelper::sqrt_double(d * d + d1 * d1) * 0.2f;
                worldObj->playSoundAtEntity(this, "random.bow", 1.0f, 1.0f / (rand->nextFloat() * 0.4f + 0.8f));
                worldObj->spawnEntityInWorld(entityarrow);
                entityarrow->setArrowHeading(d, d2 + (double)f1, d1, 1.60f, 32.0f);
                attackTime = 60;
            }
            rotationYaw = (float)((MathHelper::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
            hasAttacked = true;
        }
        return;
    }
    if (BetaContent::isBetaWorld(worldObj))
    {
        // Beta 1.7.3 skeleton: 30-tick cadence, 0.6 arrow speed, 12 spread and
        // the arrow launched 1.4 blocks above the skeleton's eye position.
        if (f < 10.0f)
        {
            double d = entity->posX - posX;
            double d1 = entity->posZ - posZ;
            if (attackTime == 0)
            {
                EntityArrow* entityarrow = new EntityArrow(worldObj, this, 1.0f);
                entityarrow->posY += 1.3999999761581421;
                double d2 = (entity->posY + (double)entity->getEyeHeight()) - 0.20000000298023224 - entityarrow->posY;
                float f1 = MathHelper::sqrt_double(d * d + d1 * d1) * 0.2f;
                worldObj->playSoundAtEntity(this, "random.bow", 1.0f, 1.0f / (rand->nextFloat() * 0.4f + 0.8f));
                worldObj->spawnEntityInWorld(entityarrow);
                entityarrow->setArrowHeading(d, d2 + (double)f1, d1, 0.6f, 12.0f);
                attackTime = 30;
            }
            rotationYaw = (float)((MathHelper::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
            hasAttacked = true;
        }
        return;
    }
    if (f < 10.0f)
    {
        double d = entity->posX - posX;
        double d1 = entity->posZ - posZ;
        if (attackTime == 0)
        {
            EntityArrow* entityarrow = new EntityArrow(worldObj, this, 1.0f);
            double d2 = (entity->posY + (double)entity->getEyeHeight()) - 0.69999998807907104 - entityarrow->posY;
            float f1 = MathHelper::sqrt_double(d * d + d1 * d1) * 0.2f;
            worldObj->playSoundAtEntity(this, "random.bow", 1.0f, 1.0f / (rand->nextFloat() * 0.4f + 0.8f));
            worldObj->spawnEntityInWorld(entityarrow);
            entityarrow->motionX = d;
            entityarrow->motionY = d2 + (double)f1;
            entityarrow->motionZ = d1;
            float f2 = MathHelper::sqrt_double(d * d + (d2 + (double)f1) * (d2 + (double)f1) + d1 * d1);
            entityarrow->motionX /= (double)f2;
            entityarrow->motionY /= (double)f2;
            entityarrow->motionZ /= (double)f2;
            entityarrow->motionX += rand->nextGaussian() * 0.0074999998323619366 * 12.0;
            entityarrow->motionY += rand->nextGaussian() * 0.0074999998323619366 * 12.0;
            entityarrow->motionZ += rand->nextGaussian() * 0.0074999998323619366 * 12.0;
            entityarrow->motionX *= 1.6;
            entityarrow->motionY *= 1.6;
            entityarrow->motionZ *= 1.6;
            float f3 = MathHelper::sqrt_double(entityarrow->motionX * entityarrow->motionX + entityarrow->motionZ * entityarrow->motionZ);
            entityarrow->prevRotationYaw = entityarrow->rotationYaw = static_cast<float>((float)(MathHelper::atan2(entityarrow->motionX, entityarrow->motionZ) * 180.0) / 3.1415927410125732);
            entityarrow->prevRotationPitch = entityarrow->rotationPitch = static_cast<float>((float)(MathHelper::atan2(entityarrow->motionY, (double)f3) * 180.0) / 3.1415927410125732);
            attackTime = 60;
        }
        rotationYaw = (float)((MathHelper::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
        hasAttacked = true;
    }
}

void EntitySkeleton::onLivingUpdate()
{
    if (worldObj->isDaytime() && !worldObj->multiplayerWorld)
    {
        float f = getEntityBrightness(1.0f);
        if (f > 0.5f && worldObj->canBlockSeeTheSky(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ)) && rand->nextFloat() * 30.0f < (f - 0.4f) * 2.0f)
        {
            setFire(BetaContent::isBetaWorld(worldObj) ? 15 : 8);
        }
    }
    EntityMob::onLivingUpdate();
}

void EntitySkeleton::onDeath(DamageSource* damagesource)
{
    EntityLiving::onDeath(damagesource);
    Entity* entity = damagesource->getSourceOfDamage();
    Entity* entity1 = damagesource->getEntity();
    if (dynamic_cast<EntityArrow*>(entity) != nullptr && dynamic_cast<EntityPlayer*>(entity1) != nullptr)
    {
        EntityPlayer* entityplayer = static_cast<EntityPlayer*>(entity1);
        double d = entityplayer->posX - posX;
        double d1 = entityplayer->posZ - posZ;
        if (d * d + d1 * d1 >= 2500.0)
        {
            entityplayer->triggerAchievement(AchievementList::snipeSkeleton);
        }
    }
}

EnumCreatureAttribute EntitySkeleton::getCreatureAttribute() const
{
    return EnumCreatureAttribute::undead;
}

int EntitySkeleton::getDropItemId()
{
    return Item::arrow->shiftedIndex;
}

ItemStack* EntitySkeleton::getHeldItem()
{
    static ItemStack item(Item::bow, 1);
    return &item;
}

void EntitySkeleton::dropFewItems(bool, int i)
{
    if (BetaContent::isBetaWorld(worldObj) || PocketContent::isPocketWorld(worldObj))
    {
        int j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::arrow->shiftedIndex, 1);
        }
        j = rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            dropItem(Item::bone->shiftedIndex, 1);
        }
        return;
    }
    int j = rand->nextInt(3 + i);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::arrow->shiftedIndex, 1);
    }
    j = rand->nextInt(3 + i);
    for (int l = 0; l < j; l++)
    {
        dropItem(Item::bone->shiftedIndex, 1);
    }
}

} // namespace RevisionEngine
