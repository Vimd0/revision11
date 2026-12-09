#pragma once

#include "world/entity/EntityHanging.h"

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// a wall-mounted frame that holds a single item
// (watchable object 2) which the player can rotate (watchable object 3).
class EntityItemFrame : public EntityHanging
{
public:
    EntityItemFrame(World* world);
    EntityItemFrame(World* world, int x, int y, int z, int direction);

    const std::string getEntityString() override;
    bool isInRangeToRenderDist(double d) override;
    bool interact(EntityPlayer* entityplayer) override;

    ItemStack* getDisplayedItem();
    void setDisplayedItem(ItemStack* itemstack);
    int getRotation();
    void setItemRotation(int i);

    int getWidthPixels() const override;
    int getHeightPixels() const override;
    void dropItemStack() override;

protected:
    int placementDirection(int rawDirection) const override;

    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    float itemDropChance;
};

} // namespace RevisionEngine
