#pragma once

#include <string>

namespace RevisionEngine
{

class Entity;
class EntityLiving;
class EntityPlayer;
class EntityArrow;

// Named damage sources with the context of a hit.
class DamageSource
{
public:
    static DamageSource* inFire;
    static DamageSource* onFire;
    static DamageSource* lava;
    static DamageSource* inWall;
    static DamageSource* drown;
    static DamageSource* starve;
    static DamageSource* cactus;
    static DamageSource* fall;
    static DamageSource* outOfWorld;
    static DamageSource* generic;
    static DamageSource* explosion;
    static DamageSource* magic;
    static DamageSource* dragonbreath;

    static DamageSource* causeMobDamage(EntityLiving* entityliving);
    static DamageSource* causePlayerDamage(EntityPlayer* entityplayer);
    static DamageSource* causeArrowDamage(EntityArrow* entityarrow, Entity* entity);
    static DamageSource* causeFireballDamage(Entity* entity, Entity* entity1);
    static DamageSource* causeIndirectMagicDamage(Entity* entity, Entity* entity1);

    DamageSource(const std::string& s);

    bool isProjectile() const;
    DamageSource* setProjectile();
    bool isUnblockable() const;
    float getHungerDamage() const;
    bool canHarmInCreative() const;
    DamageSource* setDamageBypassesArmor();
    DamageSource* setDamageAllowedInCreativeMode();
    DamageSource* setFireDamage();
    bool fireDamage() const;
    std::string getDamageType() const;
    virtual std::string getDeathMessage(EntityLiving* entityLiving);

    virtual Entity* getSourceOfDamage();
    virtual Entity* getEntity();

    std::string damageType;

private:
    bool unblockable;
    bool isDamageAllowedInCreativeMode;
    float hungerDamage;
    bool fireDamageFlag;
    bool projectile;
};

} // namespace RevisionEngine
