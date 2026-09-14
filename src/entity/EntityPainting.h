#pragma once

#include "entity/Entity.h"
#include "renderer/EnumArt.h"

namespace RevisionEngine
{

class EntityLightningBolt;

class EntityPainting : public Entity
{
public:
    EntityPainting(World* world);
    EntityPainting(World* world, int x, int y, int z, int direction);
    EntityPainting(World* world, int x, int y, int z, int direction, const std::string& artTitle);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool canBeCollidedWith() override;
    bool attackEntityFrom(DamageSource* ds, int amount) override;
    void onStruckByLightning(EntityLightningBolt* bolt) override;
    void moveEntity(double d, double d1, double d2) override;
    void addVelocity(double d, double d1, double d2) override;

    bool canStay();

    // Public per the Java reference (RenderPainting reads art and direction).
    EnumArt art;
    int xPosition;
    int yPosition;
    int zPosition;
    int getDirection() const;

    void func_412_b(int i);

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    int tickCounter1;
    int direction;

    float func_411_c(int i);
};

} // namespace RevisionEngine
