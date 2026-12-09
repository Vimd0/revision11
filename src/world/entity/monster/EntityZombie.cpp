#include "world/entity/monster/EntityZombie.h"

#include "world/entity/DataWatcher.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityZombie::EntityZombie(World* world) : EntityMob(world)
{
    entityInit();
    texture = "/mob/zombie.png";
    moveSpeed = 0.5f;
    attackStrength = 4;
    setSize(0.6f, 1.8f);
    setEntityHealth(getMaxHealth());
}

const std::string EntityZombie::getEntityString()
{
    return "Zombie";
}

void EntityZombie::entityInit()
{
    EntityLiving::entityInit();
}

int EntityZombie::getMaxHealth()
{
    return 20;
}

void EntityZombie::onLivingUpdate()
{
    if (worldObj->isDaytime() && !worldObj->multiplayerWorld)
    {
        float f = getEntityBrightness(1.0f);
        if (f > 0.5f && worldObj->canBlockSeeTheSky(MathHelper::floor_double(posX), MathHelper::floor_double(boundingBox->minY), MathHelper::floor_double(posZ)) && rand->nextFloat() * 30.0f < (f - 0.4f) * 2.0f)
        {
            setFire(BetaContent::isBetaWorld(worldObj) ? 15 : 8);
        }
    }
    EntityMob::onLivingUpdate();
}

EnumCreatureAttribute EntityZombie::getCreatureAttribute() const
{
    return EnumCreatureAttribute::undead;
}

std::string EntityZombie::getLivingSound()
{
    return "mob.zombie";
}

std::string EntityZombie::getHurtSound()
{
    return "mob.zombiehurt";
}

std::string EntityZombie::getDeathSound()
{
    return "mob.zombiedeath";
}

int EntityZombie::getDropItemId()
{
    if (PocketContent::isPocketWorld(worldObj))
    {
        return 0;
    }
    return BetaContent::isBetaWorld(worldObj) ? Item::feather->shiftedIndex : Item::rottenFlesh->shiftedIndex;
}

void EntityZombie::dropFewItems(bool flag, int i)
{
    if (!PocketContent::isPocketWorld(worldObj))
    {
        EntityMob::dropFewItems(flag, i);
        return;
    }
    // Pocket has a one-in-four chance to drop a feather.
    if (rand->nextInt(4) == 0)
    {
        dropItem(Item::feather->shiftedIndex, rand->nextInt(1) + 1);
    }
}

} // namespace RevisionEngine
