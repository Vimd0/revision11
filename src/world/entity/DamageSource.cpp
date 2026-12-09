#include "world/entity/DamageSource.h"

#include "locale/StatCollector.h"
#include "world/entity/EntityDamageSource.h"
#include "world/entity/EntityDamageSourceIndirect.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"

namespace RevisionEngine
{

DamageSource* DamageSource::inFire = (new DamageSource("inFire"))->setFireDamage();
DamageSource* DamageSource::onFire = (new DamageSource("onFire"))->setDamageBypassesArmor()->setFireDamage();
DamageSource* DamageSource::lava = (new DamageSource("lava"))->setFireDamage();
DamageSource* DamageSource::inWall = (new DamageSource("inWall"))->setDamageBypassesArmor();
DamageSource* DamageSource::drown = (new DamageSource("drown"))->setDamageBypassesArmor();
DamageSource* DamageSource::starve = (new DamageSource("starve"))->setDamageBypassesArmor();
DamageSource* DamageSource::cactus = new DamageSource("cactus");
DamageSource* DamageSource::fall = (new DamageSource("fall"))->setDamageBypassesArmor();
DamageSource* DamageSource::outOfWorld = (new DamageSource("outOfWorld"))->setDamageBypassesArmor()->setDamageAllowedInCreativeMode();
DamageSource* DamageSource::generic = (new DamageSource("generic"))->setDamageBypassesArmor();
DamageSource* DamageSource::explosion = new DamageSource("explosion");
DamageSource* DamageSource::magic = (new DamageSource("magic"))->setDamageBypassesArmor();
DamageSource* DamageSource::dragonbreath = (new DamageSource("dragonbreath"))->setDamageBypassesArmor();

DamageSource* DamageSource::causeMobDamage(EntityLiving* entityliving)
{
    return new EntityDamageSource("mob", entityliving);
}

DamageSource* DamageSource::causePlayerDamage(EntityPlayer* entityplayer)
{
    return new EntityDamageSource("player", entityplayer);
}

DamageSource* DamageSource::causeArrowDamage(EntityArrow* entityarrow, Entity* entity)
{
    return (new EntityDamageSourceIndirect("arrow", entityarrow, entity))->setProjectile();
}

DamageSource* DamageSource::causeFireballDamage(Entity* entity, Entity* entity1)
{
    return (new EntityDamageSourceIndirect("fireball", entity, entity1))->setFireDamage()->setProjectile();
}

DamageSource* DamageSource::causeIndirectMagicDamage(Entity* entity, Entity* entity1)
{
    return (new EntityDamageSourceIndirect("indirectMagic", entity, entity1))->setDamageBypassesArmor();
}

DamageSource::DamageSource(const std::string& s) : unblockable(false), isDamageAllowedInCreativeMode(false), hungerDamage(0.3f), fireDamageFlag(false), projectile(false), damageType(s)
{
}

bool DamageSource::isProjectile() const
{
    return projectile;
}

DamageSource* DamageSource::setProjectile()
{
    projectile = true;
    return this;
}

bool DamageSource::isUnblockable() const
{
    return unblockable;
}

float DamageSource::getHungerDamage() const
{
    return hungerDamage;
}

bool DamageSource::canHarmInCreative() const
{
    return isDamageAllowedInCreativeMode;
}

DamageSource* DamageSource::setDamageBypassesArmor()
{
    unblockable = true;
    hungerDamage = 0.0f;
    return this;
}

DamageSource* DamageSource::setDamageAllowedInCreativeMode()
{
    isDamageAllowedInCreativeMode = true;
    return this;
}

DamageSource* DamageSource::setFireDamage()
{
    fireDamageFlag = true;
    return this;
}

bool DamageSource::fireDamage() const
{
    return fireDamageFlag;
}

std::string DamageSource::getDamageType() const
{
    return damageType;
}

Entity* DamageSource::getSourceOfDamage()
{
    return getEntity();
}

Entity* DamageSource::getEntity()
{
    return nullptr;
}

std::string DamageSource::getDeathMessage(EntityLiving* entityLiving)
{
    // Java 1.5.2 DamageSource.getDeathMessage: use the ".player" variant
    // when a revenge target exists and is translated.
    EntityLiving* revengeTarget = entityLiving->getAttackingEntity();
    std::string baseKey = "death.attack." + damageType;
    std::string playerKey = baseKey + ".player";

    if (revengeTarget != nullptr && StatCollector::canTranslate(playerKey))
    {
        return StatCollector::translateToLocalFormatted(playerKey, {entityLiving->getTranslatedEntityName(), revengeTarget->getTranslatedEntityName()});
    }
    return StatCollector::translateToLocalFormatted(baseKey, {entityLiving->getTranslatedEntityName()});
}

} // namespace RevisionEngine
