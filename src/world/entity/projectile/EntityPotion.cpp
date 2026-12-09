#include "world/entity/projectile/EntityPotion.h"

#include "world/entity/EntityLiving.h"
#include "world/item/ItemPotion.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"

#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;
using RevisionEngine::util::MovingObjectPosition;

EntityPotion::EntityPotion(World* world) : EntityThrowable(world), potionDamage(0)
{
    setSize(0.25f, 0.25f);
}

EntityPotion::EntityPotion(World* world, EntityLiving* entityliving) : EntityThrowable(world, entityliving), potionDamage(0)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntityPotion::EntityPotion(World* world, EntityLiving* entityliving, int i) : EntityThrowable(world, entityliving), potionDamage(i)
{
    setSize(0.25f, 0.25f);
    launch();
}

EntityPotion::EntityPotion(World* world, double d, double d1, double d2) : EntityThrowable(world, d, d1, d2), potionDamage(0)
{
    setSize(0.25f, 0.25f);
}

EntityPotion::EntityPotion(World* world, double d, double d1, double d2, int i) : EntityThrowable(world, d, d1, d2), potionDamage(i)
{
    setSize(0.25f, 0.25f);
}

const std::string EntityPotion::getEntityString()
{
    return "Potion";
}

float EntityPotion::func_40075_e()
{
    return 0.05f;
}

float EntityPotion::func_40077_c()
{
    return 0.5f;
}

float EntityPotion::func_40074_d()
{
    return -20.0f;
}

void EntityPotion::onThrowableCollision(MovingObjectPosition* movingobjectposition)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    splashEffect(movingobjectposition);
    worldObj->playAuxSFX(2002, MathHelper::floor_double(posX + 0.5), MathHelper::floor_double(posY + 0.5), MathHelper::floor_double(posZ + 0.5), potionDamage);
    setEntityDead();
}

void EntityPotion::splashEffect(MovingObjectPosition* movingobjectposition)
{
    if (worldObj->usesLegacyFeatureRules())
    {
        return;
    }
    std::vector<PotionEffect> list = Item::potion->getEffectNamesFromDamage(potionDamage);
    if (list.empty())
    {
        return;
    }
    RevisionEngine::util::AxisAlignedBB* afakebb = boundingBox->expand(4.0, 2.0, 4.0);
    std::vector<Entity*> entities = worldObj->getEntitiesWithinAABB<EntityLiving>(afakebb);
    for (std::size_t k = 0; k < entities.size(); k++)
    {
        Entity* entity = entities[k];
        EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
        if (entityliving == nullptr || entityliving->isDead)
        {
            continue;
        }
        double d = getDistanceSqToEntity(entity);
        if (d >= 16.0)
        {
            continue;
        }
        double d1 = 1.0 - MathHelper::sqrt_double(d) / 4.0;
        if (entity == movingobjectposition->entityHit)
        {
            d1 = 1.0;
        }
        for (std::size_t l = 0; l < list.size(); l++)
        {
            const PotionEffect& potioneffect = list[l];
            int i = potioneffect.getPotionID();
            if (Potion::potionTypes[i]->isInstant())
            {
                Potion::potionTypes[i]->affectEntity(throwingEntity, entityliving, potioneffect.getAmplifier(), d1);
            }
            else
            {
                int j = static_cast<int>(d1 * static_cast<double>(potioneffect.getDuration()) + 0.5);
                if (j > 20)
                {
                    entityliving->addPotionEffect(new PotionEffect(i, j, potioneffect.getAmplifier()));
                }
            }
        }
    }
}

std::string EntityPotion::getEntityTexture()
{
    return "";
}

float EntityPotion::getShadowSize()
{
    return 0.0f;
}

void EntityPotion::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityThrowable::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setInteger("PotionDamage", potionDamage);
}

void EntityPotion::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityThrowable::readEntityFromNBT(nbttagcompound);
    potionDamage = nbttagcompound->getInteger("PotionDamage");
}

} // namespace RevisionEngine
