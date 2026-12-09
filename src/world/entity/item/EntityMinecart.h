#pragma once

#include "world/entity/Entity.h"
#include "world/inventory/IInventory.h"

#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
class NBTTagList;
}

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// vehicle that follows track shape (including powered-slope metadata),
// supports chest (type 1) and furnace (type 2) variants, and interacts with
// players via mount / chest GUI / coal fueling. Implements IInventory for the chest cart.
class EntityMinecart : public Entity, public IInventory
{
public:
    EntityMinecart(World* world);
    EntityMinecart(World* world, double d, double d1, double d2, int i);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void performHurtAnimation() override;
    bool canBeCollidedWith() override;
    bool canBePushed() override;
    float getShadowSize() override;
    void applyEntityCollision(Entity* entity) override;
    double getMountedYOffset() override;
    bool interact(EntityPlayer* entityplayer) override;
    void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i) override;
    void setVelocity(double d, double d1, double d2) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBox(Entity* entity) override;
    RevisionEngine::util::AxisAlignedBB* getBoundingBox() override;
    void setEntityDead() override;

    int getSizeInventory() override;
    ItemStack* getStackInSlot(int i) override;
    ItemStack* decrStackSize(int i, int j) override;
    void setInventorySlotContents(int i, ItemStack* itemstack) override;
    std::string getInvName() override;
    int getInventoryStackLimit() override;
    void onInventoryChanged() override;
    bool isUseableByPlayer(EntityPlayer* entityplayer) override;
    void openChest() override;
    void closeChest() override;

    RevisionEngine::util::Vec3D* func_515_a(double d, double d1, double d2, double d3);
    RevisionEngine::util::Vec3D* func_514_g(double d, double d1, double d2);

    void func_41024_b(int i);
    int func_41025_i();
    void func_41028_c(int i);
    int func_41023_l();
    void func_41029_h(int i);
    int func_41030_m();

    int minecartType;
    double pushX;
    double pushZ;

protected:
    void entityInit() override;
    bool canTriggerWalking() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool isMinecartPowered();
    void setMinecartPowered(bool flag);

private:
    ItemStack* cargoItems[36];
    int fuel;
    bool field_856_i;
    int minecartPosRotationIncrements;
    double minecartX;
    double minecartY;
    double minecartZ;
    double minecartYaw;
    double minecartPitch;
    double velocityX;
    double velocityY;
    double velocityZ;
};

} // namespace RevisionEngine

