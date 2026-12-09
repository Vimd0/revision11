#pragma once

#include "world/entity/player/EntityPlayer.h"

#include <string>

namespace RevisionEngine
{

class ItemStack;
class World;

// A remote player as seen by the client; movement is interpolated from
// server-received positions rather than simulated locally.
class EntityOtherPlayerMP : public EntityPlayer
{
public:
    float field_20924_a;

    EntityOtherPlayerMP(World* world, const std::string& s);
    ~EntityOtherPlayerMP() override = default;

    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i) override;
    void onUpdate() override;
    float getShadowSize() override;
    void onLivingUpdate() override;
    void outfitWithItem(int i, int j, int k) override;
    void func_6420_o() override;
    float getEyeHeight() override;

protected:
    void resetHeight() override;

private:
    bool field_35218_b;
    int otherPlayerMPPosRotationIncrements;
    double otherPlayerMPX;
    double otherPlayerMPY;
    double otherPlayerMPZ;
    double otherPlayerMPYaw;
    double otherPlayerMPPitch;
};

} // namespace RevisionEngine