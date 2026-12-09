#pragma once

#include "world/entity/Entity.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class DamageSource;
class EntityLiving;
class EntityPlayer;
class World;
// Arrow projectile that hits blocks and entities.
class EntityArrow : public Entity
{
public:
    std::string texture;

    bool doesArrowBelongToPlayer;
    int arrowShake;
    EntityLiving* shootingEntity;
    bool arrowCritical;
    bool fromEnchantedBow;

    // bow/skeleton launch strength; the ctor launches at f * 1.5F (full draw
    // from a bow passes f * 2.0F, yielding net speed f * 3.0F).
    EntityArrow(World* world, EntityLiving* shooter, float f);
    EntityArrow(World* world, double x, double y, double z, double motX, double motY, double motZ);
    EntityArrow(World* world, double x, double y, double z);
    EntityArrow(World* world);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* ds, int amount) override;
    void onCollideWithPlayer(EntityPlayer* player) override;
    // Entity default (false) and therefore are never hit by other projectiles.
    float getShadowSize() override;
    EntityLiving* getShootingEntity();
    // Java's public arrowShake counter (stuck-in-ground wobble).
    int getArrowShake() const;
    void setVelocity(double d, double d1, double d2) override;
    void setArrowHeading(double d, double d1, double d2, float f, float f1);
    void func_46024_b(double d); // set damage
    double func_46025_l();       // get damage
    void func_46023_b(int i);    // set knockback

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* tag) override;
    void readEntityFromNBT(nbt::NBTTagCompound* tag) override;

private:
    int xTile, yTile, zTile;
    int inTile, inData;
    bool inGround;
    int ticksInGround;
    int ticksInAir;
    double damage;       // field_46026_at
    int arrowKnockback;  // field_46027_au
};

} // namespace RevisionEngine

