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
class EntityLightningBolt;
class World;

// A wall-mounted entity that lives at a tile
// position facing one of four directions, and drops itself when its support
// vanishes or it is knocked off the wall.
class EntityHanging : public Entity
{
public:
    EntityHanging(World* world);
    EntityHanging(World* world, int x, int y, int z, int direction);

    void setDirection(int i);
    void onUpdate() override;
    bool onValidSurface();
    bool canBeCollidedWith() override;
    bool func_85031_j(Entity* entity) override;
    bool attackEntityFrom(DamageSource* ds, int amount) override;
    void moveEntity(double d, double d1, double d2) override;
    void addVelocity(double d, double d1, double d2) override;

    int xPosition;
    int yPosition;
    int zPosition;
    int getDirection() const;

    // Java 1.5.2 func_82329_d / func_82330_g: the artwork size in pixels.
    virtual int getWidthPixels() const = 0;
    virtual int getHeightPixels() const = 0;
    virtual void dropItemStack() = 0;

protected:
    virtual int placementDirection(int rawDirection) const;

    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    int tickCounter1;
    int direction;

    static float offsetForPixelSize(int i);
};

} // namespace RevisionEngine
