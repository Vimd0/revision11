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
class EntityPlayer;
class ItemStack;
class World;
// Dropped item entity with pickup delay and stack data.
class EntityItem : public Entity
{
public:
    ItemStack* item;
    int age;
    int delayBeforeCanPickup;
    float field_804_d;

    EntityItem(World* world, double d, double d1, double d2, ItemStack* itemstack);
    explicit EntityItem(World* world);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool handleWaterMovement() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void onCollideWithPlayer(EntityPlayer* entityplayer) override;

    bool combineItems(EntityItem* other);

    void setAgeToCreativeDespawnTime();

protected:
    bool canTriggerWalking() override;
    void dealFireDamage(int i) override;
    void entityInit() override;
    void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    int health;
    void searchForOtherItemsNearby();
};

} // namespace RevisionEngine

