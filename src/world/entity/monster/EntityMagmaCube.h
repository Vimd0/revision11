#pragma once

#include "world/entity/monster/EntitySlime.h"

namespace RevisionEngine
{

class EntityPlayer;

// Variant of the slime. Overrides the factory, jump dynamics,
// sounds, drops, and spawn rules from EntitySlime; crucially, func_40132_ae()
// returns an EntityMagmaCube so it splits into magma cubes (not slimes).
class EntityMagmaCube : public EntitySlime
{
public:
    explicit EntityMagmaCube(World* world);

    const std::string getEntityString() override;
    bool getCanSpawnHere() override;
    int getTotalArmorValue() override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    bool isBurning() override;
    void dropFewItems(bool flag, int i) override;
    bool handleLavaMovement() override;

protected:
    std::string func_40135_ac() override;  // "flame" particle
    EntitySlime* func_40132_ae() override; // factory -> new EntityMagmaCube
    int getDropItemId() override;
    int getJumpDelay() override;           // Java func_40131_af (x4)
    void func_40136_ag() override;         // squishFactor *= 0.9
    void jump() override;
    void fall(float f) override;
    bool func_40137_ah() override;         // true
    int func_40130_ai() override;          // super + 2
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    std::string func_40138_aj() override;  // magmacube.big / magmacube.small
    bool func_40134_ak() override;         // true
};

} // namespace RevisionEngine

