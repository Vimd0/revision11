#include "world/entity/player/EntityOtherPlayerMP.h"

#include "world/entity/DamageSource.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "util/MathHelper.h"
#include "world/level/World.h"

#include <cmath>
using RevisionEngine::util::MathHelper;

namespace RevisionEngine
{

EntityOtherPlayerMP::EntityOtherPlayerMP(World* world, const std::string& s) : EntityPlayer(world), field_20924_a(0.0f), field_35218_b(false), otherPlayerMPPosRotationIncrements(0), otherPlayerMPX(0.0), otherPlayerMPY(0.0), otherPlayerMPZ(0.0), otherPlayerMPYaw(0.0), otherPlayerMPPitch(0.0)
{
    username = s;
    yOffset = 0.0f;
    stepHeight = 0.0f;
    noClip = true;
    field_22062_y = 0.25f;
    renderDistanceWeight = 10.0;
}

void EntityOtherPlayerMP::resetHeight()
{
    yOffset = 0.0f;
}

bool EntityOtherPlayerMP::attackEntityFrom(DamageSource*, int)
{
    return true;
}

void EntityOtherPlayerMP::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    otherPlayerMPX = d;
    otherPlayerMPY = d1;
    otherPlayerMPZ = d2;
    otherPlayerMPYaw = f;
    otherPlayerMPPitch = f1;
    otherPlayerMPPosRotationIncrements = i;
}

void EntityOtherPlayerMP::onUpdate()
{
    field_22062_y = 0.0f;
    EntityPlayer::onUpdate();
    field_705_Q = field_704_R;
    double d = posX - prevPosX;
    double d1 = posZ - prevPosZ;
    float f = MathHelper::sqrt_double(d * d + d1 * d1) * 4.0f;
    if (f > 1.0f)
    {
        f = 1.0f;
    }
    field_704_R += (f - field_704_R) * 0.4f;
    field_703_S += field_704_R;
    if (!field_35218_b && isEating() && inventory->mainInventory[inventory->currentItem] != nullptr)
    {
        ItemStack* itemstack = inventory->mainInventory[inventory->currentItem];
        setItemInUse(inventory->mainInventory[inventory->currentItem], Item::itemsList[itemstack->itemID]->getMaxItemUseDuration(itemstack));
        field_35218_b = true;
    }
    else if (field_35218_b && !isEating())
    {
        clearItemInUse();
        field_35218_b = false;
    }
}

float EntityOtherPlayerMP::getShadowSize()
{
    return 0.0f;
}

void EntityOtherPlayerMP::onLivingUpdate()
{
    EntityPlayer::updateEntityActionState();
    if (otherPlayerMPPosRotationIncrements > 0)
    {
        double d = posX + (otherPlayerMPX - posX) / static_cast<double>(otherPlayerMPPosRotationIncrements);
        double d1 = posY + (otherPlayerMPY - posY) / static_cast<double>(otherPlayerMPPosRotationIncrements);
        double d2 = posZ + (otherPlayerMPZ - posZ) / static_cast<double>(otherPlayerMPPosRotationIncrements);
        double d3;
        for (d3 = otherPlayerMPYaw - static_cast<double>(rotationYaw); d3 < -180.0; d3 += 360.0)
        {
        }
        for (; d3 >= 180.0; d3 -= 360.0)
        {
        }
        rotationYaw += static_cast<float>(d3 / static_cast<double>(otherPlayerMPPosRotationIncrements));
        rotationPitch += static_cast<float>((otherPlayerMPPitch - static_cast<double>(rotationPitch)) / static_cast<double>(otherPlayerMPPosRotationIncrements));
        otherPlayerMPPosRotationIncrements--;
        setPosition(d, d1, d2);
        setRotation(rotationYaw, rotationPitch);
    }
    prevCameraYaw = cameraYaw;
    float f = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
    float f1 = static_cast<float>(std::atan(-motionY * 0.20000000298023224)) * 15.0f;
    if (f > 0.1f)
    {
        f = 0.1f;
    }
    if (!onGround || getEntityHealth() <= 0)
    {
        f = 0.0f;
    }
    if (onGround || getEntityHealth() <= 0)
    {
        f1 = 0.0f;
    }
    cameraYaw += (f - cameraYaw) * 0.4f;
    cameraPitch += (f1 - cameraPitch) * 0.8f;
}

void EntityOtherPlayerMP::outfitWithItem(int i, int j, int k)
{
    if (j >= static_cast<int>(Item::itemsList.size()))
    {
        return;
    }
    ItemStack* itemstack = nullptr;
    if (j >= 0)
    {
        itemstack = new ItemStack(j, 1, k);
    }
    if (i == 0)
    {
        if (inventory->currentItem < 0 || inventory->currentItem >= 36)
        {
            delete itemstack;
            return;
        }
        inventory->mainInventory[inventory->currentItem] = itemstack;
    }
    else if (i >= 1 && i <= 4)
    {
        inventory->armorInventory[i - 1] = itemstack;
    }
    else
    {
        delete itemstack;
    }
}

void EntityOtherPlayerMP::func_6420_o()
{
}

float EntityOtherPlayerMP::getEyeHeight()
{
    return 1.82f;
}

} // namespace RevisionEngine
