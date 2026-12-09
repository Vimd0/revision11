#include "world/entity/monster/EntityCaveSpider.h"

#include "world/entity/DamageSource.h"
#include "world/entity/EntityLiving.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/level/World.h"

namespace RevisionEngine
{

EntityCaveSpider::EntityCaveSpider(World* world) : EntitySpider(world)
{
    texture = "/mob/cavespider.png";
    setSize(0.7f, 0.5f);
    setEntityHealth(getMaxHealth());
}

const std::string EntityCaveSpider::getEntityString()
{
    return "CaveSpider";
}

int EntityCaveSpider::getMaxHealth()
{
    return 12;
}

float EntityCaveSpider::spiderScaleAmount()
{
    return 0.7f;
}

bool EntityCaveSpider::attackEntityAsMob(Entity* entity)
{
    if (EntityMob::attackEntityAsMob(entity))
    {
        if (dynamic_cast<EntityLiving*>(entity) != nullptr)
        {
            int duration = 0;
            if (worldObj->difficultySetting > 1)
            {
                if (worldObj->difficultySetting == 2)
                {
                    duration = 7;
                }
                else if (worldObj->difficultySetting == 3)
                {
                    duration = 15;
                }
            }
            if (duration > 0)
            {
                dynamic_cast<EntityLiving*>(entity)->addPotionEffect(new PotionEffect(Potion::poison->id, duration * 20, 0));
            }
        }
        return true;
    }
    else
    {
        return false;
    }
}

} // namespace RevisionEngine
