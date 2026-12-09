#include "world/entity/monster/EntitySpider.h"

#include "world/entity/DataWatcher.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySpider::EntitySpider(World* world) : EntityMob(world)
{
    entityInit();
    texture = "/mob/spider.png";
    setSize(1.4f, 0.9f);
    moveSpeed = PocketContent::isPocketWorld(world) ? 0.5f : 0.8f;
    setEntityHealth(getMaxHealth());
}

const std::string EntitySpider::getEntityString()
{
    return "Spider";
}

void EntitySpider::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
}

int EntitySpider::getMaxHealth()
{
    return 16;
}

void EntitySpider::onUpdate()
{
    EntityMob::onUpdate();
    if (!worldObj->multiplayerWorld)
    {
        func_40148_a(isCollidedHorizontally);
    }
}

Entity* EntitySpider::findPlayerToAttack()
{
    float f = getEntityBrightness(1.0f);
    if (f < 0.5f)
    {
        double d = 16.0;
        return static_cast<Entity*>(worldObj->getClosestVulnerablePlayerToEntity(this, d));
    }
    else
    {
        return nullptr;
    }
}

void EntitySpider::attackEntity(Entity* entity, float f)
{
    float f1 = getEntityBrightness(1.0f);
    if (f1 > 0.5f && rand->nextInt(100) == 0)
    {
        entityToAttack = nullptr;
        return;
    }
    if (f > 2.0f && f < 6.0f && rand->nextInt(10) == 0 && onGround)
    {
        double d = entity->posX - posX;
        double d1 = entity->posZ - posZ;
        float f2 = MathHelper::sqrt_double(d * d + d1 * d1);
        motionX = (d / (double)f2) * 0.5 * 0.80000001192092896 + motionX * 0.20000000298023224;
        motionZ = (d1 / (double)f2) * 0.5 * 0.80000001192092896 + motionZ * 0.20000000298023224;
        motionY = 0.40000000596046448;
    }
    EntityMob::attackEntity(entity, f);
}

bool EntitySpider::func_40126_a(PotionEffect* potioneffect)
{
    if (potioneffect->getPotionID() == Potion::poison->id)
    {
        return false;
    }
    else
    {
        return EntityLiving::func_40126_a(potioneffect);
    }
}

EnumCreatureAttribute EntitySpider::getCreatureAttribute() const
{
    return EnumCreatureAttribute::arthropod;
}

double EntitySpider::getMountedYOffset()
{
    return (double)height * 0.75 - 0.5;
}

bool EntitySpider::canTriggerWalking()
{
    return false;
}

bool EntitySpider::isOnLadder()
{
    return func_40149_l_();
}

void EntitySpider::setInWeb()
{
}

std::string EntitySpider::getLivingSound()
{
    return "mob.spider";
}

std::string EntitySpider::getHurtSound()
{
    return "mob.spider";
}

std::string EntitySpider::getDeathSound()
{
    return "mob.spiderdeath";
}

int EntitySpider::getDropItemId()
{
    return Item::silk->shiftedIndex;
}

void EntitySpider::dropFewItems(bool flag, int i)
{
    EntityMob::dropFewItems(flag, i);
    if (!BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj) && flag && (rand->nextInt(3) == 0 || rand->nextInt(1 + i) > 0))
    {
        dropItem(Item::spiderEye->shiftedIndex, 1);
    }
}

bool EntitySpider::func_40149_l_()
{
    return (dataWatcher->getWatchableObjectByte(16) & 1) != 0;
}

void EntitySpider::func_40148_a(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    if (flag)
    {
        byte0 |= 1;
    }
    else
    {
        byte0 &= 0xfe;
    }
    dataWatcher->updateObject(16, byte0);
}

float EntitySpider::spiderScaleAmount()
{
    return 1.0f;
}

} // namespace RevisionEngine

