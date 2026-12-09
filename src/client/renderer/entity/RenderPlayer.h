#pragma once

#include "client/renderer/entity/RenderLiving.h"

#include <string>

namespace RevisionEngine
{

class EntityPlayer;
class ModelBiped;

// Draws players with their skin, armor, cloak, ears, and name tag.
class RenderPlayer : public RenderLiving
{
public:
    RenderPlayer();

    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void drawFirstPersonHand();

protected:
    int setArmorModel(EntityPlayer* entityplayer, int i, float f);
    void renderPlayer(EntityPlayer* entityplayer, double d, double d1, double d2, float f, float f1);
    void renderSpecials(EntityPlayer* entityplayer, float f);
    void renderName(EntityPlayer* entityplayer, double d, double d1, double d2);
    void renderPlayerScale(EntityPlayer* entityplayer, float f);
    void renderPlayerSleep(EntityPlayer* entityplayer, double d, double d1, double d2);
    void rotatePlayer(EntityPlayer* entityplayer, float f, float f1, float f2);

    void renderLivingAt(EntityLiving* entityliving, double d, double d1, double d2) override;
    void rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    void renderEquippedItems(EntityLiving* entityliving, float f) override;
    void passSpecialRender(EntityLiving* entityliving, double d, double d1, double d2) override;
    void preRenderCallback(EntityLiving* entityliving, float f) override;

private:
    ModelBiped* modelBipedMain;
    ModelBiped* modelArmorChestplate;
    ModelBiped* modelArmor;

    static const std::string armorFilenamePrefix[5];
};

} // namespace RevisionEngine

