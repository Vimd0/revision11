#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class World;

// projectile thrown at the stronghold: it launches toward the stronghold
// position given by func_40090_a, trails portal (bubble in water) particles,
// and despawns after ~80 ticks either dropping an eye of ender or shattering
// with the 2003 world effect (shatterOrDrop picked 4 in 5 at launch).
class EntityEnderEye : public Entity
{
public:
    int field_40096_a; // vestigial public field (initialized but never read)

    explicit EntityEnderEye(World* world);
    EntityEnderEye(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;

    void func_40090_a(double d, int i, double d1);

    void setVelocity(double d, double d1, double d2) override;
    void onUpdate() override;
    bool isInRangeToRenderDist(double d) override;
    float getShadowSize() override;
    float getEntityBrightness(float f) override;
    int getEntityBrightnessForRender(float f) override;
    void onCollideWithPlayer(EntityPlayer* entityplayer) override;

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    double field_40094_b; // target X (or capped toward target)
    double field_40095_c; // target Y
    double field_40091_d; // target Z (or capped toward target)
    int despawnTimer;
    bool shatterOrDrop;
};

} // namespace RevisionEngine

