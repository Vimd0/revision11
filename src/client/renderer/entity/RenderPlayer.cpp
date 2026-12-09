#include "client/renderer/entity/RenderPlayer.h"

#include "platform/GL.h"
#include "client/Minecraft.h"
#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/item/EnumAction.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemArmor.h"
#include "client/renderer/ItemRenderer.h"
#include "world/item/ItemStack.h"
#include "client/model/ModelBiped.h"
#include "client/model/ModelRenderer.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

#include <string>

namespace RevisionEngine
{

const std::string RenderPlayer::armorFilenamePrefix[5] = {"cloth", "chain", "iron", "diamond", "gold"};

RenderPlayer::RenderPlayer() : RenderLiving(new ModelBiped(0.0f), 0.5f), modelBipedMain(static_cast<ModelBiped*>(mainModel)), modelArmorChestplate(new ModelBiped(1.0f)), modelArmor(new ModelBiped(0.5f))
{
}

int RenderPlayer::setArmorModel(EntityPlayer* entityplayer, int i, float f)
{
    (void)f;
    ItemStack* itemstack = entityplayer->inventory->armorItemInSlot(3 - i);
    if (itemstack != nullptr)
    {
        Item* item = itemstack->getItem();
        ItemArmor* itemarmor = dynamic_cast<ItemArmor*>(item);
        if (itemarmor != nullptr)
        {
            loadTexture("/armor/" + armorFilenamePrefix[itemarmor->renderIndex] + "_" + (i != 2 ? "1" : "2") + ".png");
            ModelBiped* modelbiped = i != 2 ? modelArmorChestplate : modelArmor;
            modelbiped->bipedHead->showModel = i == 0;
            modelbiped->bipedHeadwear->showModel = i == 0;
            modelbiped->bipedBody->showModel = i == 1 || i == 2;
            modelbiped->bipedRightArm->showModel = i == 1;
            modelbiped->bipedLeftArm->showModel = i == 1;
            modelbiped->bipedRightLeg->showModel = i == 2 || i == 3;
            modelbiped->bipedLeftLeg->showModel = i == 2 || i == 3;
            setRenderPassModel(modelbiped);
            return !itemstack->isItemEnchanted() ? 1 : 15;
        }
    }
    return -1;
}

void RenderPlayer::renderPlayer(EntityPlayer* entityplayer, double d, double d1, double d2, float f, float f1)
{
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    modelArmorChestplate->heldItemRight = modelArmor->heldItemRight = modelBipedMain->heldItemRight = itemstack == nullptr ? 0 : 1;
    if (itemstack != nullptr && entityplayer->func_35205_Y() > 0)
    {
        EnumAction enumaction = itemstack->getItemUseAction();
        if (enumaction == EnumAction::block)
        {
            modelArmorChestplate->heldItemRight = modelArmor->heldItemRight = modelBipedMain->heldItemRight = 3;
        }
        else if (enumaction == EnumAction::bow)
        {
            modelArmorChestplate->aimedBow = modelArmor->aimedBow = modelBipedMain->aimedBow = true;
        }
    }
    if (itemstack != nullptr && entityplayer->func_35205_Y() > 0 && (itemstack->getItemUseAction() == EnumAction::eat || itemstack->getItemUseAction() == EnumAction::drink))
    {
        float f5 = static_cast<float>(entityplayer->func_35205_Y()) - f1 + 1.0f;
        float f6 = 1.0f - f5 / static_cast<float>(itemstack->getMaxItemUseDuration());
        modelArmorChestplate->eating = modelArmor->eating = modelBipedMain->eating = true;
        modelArmorChestplate->eating_t = modelArmor->eating_t = modelBipedMain->eating_t = f5;
        modelArmorChestplate->eating_swing = modelArmor->eating_swing = modelBipedMain->eating_swing = f6;
    }
    else
    {
        modelArmorChestplate->eating = modelArmor->eating = modelBipedMain->eating = false;
    }
    modelArmorChestplate->isSneak = modelArmor->isSneak = modelBipedMain->isSneak = entityplayer->isSneaking();
    double d3 = d1 - static_cast<double>(entityplayer->yOffset);
    // Java: `if (entityplayer.isSneaking() && !(entityplayer instanceof
    // EntityPlayerSP)) d3 -= 0.125D;` (the not-camera-followed player shrinks
    // its rendered height while sneaking).
    if (entityplayer->isSneaking() && dynamic_cast<EntityPlayerSP*>(entityplayer) == nullptr)
    {
        d3 -= 0.125;
    }
    RenderLiving::doRenderLiving(entityplayer, d, d3, d2, f, f1);
    modelArmorChestplate->aimedBow = modelArmor->aimedBow = modelBipedMain->aimedBow = false;
    modelArmorChestplate->isSneak = modelArmor->isSneak = modelBipedMain->isSneak = false;
    modelArmorChestplate->heldItemRight = modelArmor->heldItemRight = modelBipedMain->heldItemRight = 0;
}

void RenderPlayer::renderName(EntityPlayer* entityplayer, double d, double d1, double d2)
{
    client::Minecraft* minecraft = client::Minecraft::theMinecraft;
    const bool gamertagsEnabled = minecraft == nullptr || minecraft->gameSettings == nullptr || minecraft->gameSettings->gamertag;
    if (client::Minecraft::isGuiEnabled() && gamertagsEnabled && entityplayer != renderManager->livingPlayer)
    {
        float f = 1.6f;
        float f1 = 0.01666667f * f;
        float f2 = entityplayer->getDistanceToEntity(renderManager->livingPlayer);
        float f3 = entityplayer->isSneaking() ? 32.0f : 64.0f;
        if (f2 < f3)
        {
            std::string s = entityplayer->username;
            if (!entityplayer->isSneaking())
            {
                if (entityplayer->isPlayerSleeping())
                {
                    renderLivingLabel(entityplayer, s, d, d1 - 1.5, d2, 64);
                }
                else
                {
                    renderLivingLabel(entityplayer, s, d, d1, d2, 64);
                }
            }
            else
            {
                FontRenderer* fontrenderer = getFontRendererFromRenderManager();
                glPushMatrix();
                glTranslatef(static_cast<float>(d) + 0.0f, static_cast<float>(d1) + 2.3f, static_cast<float>(d2));
                glNormal3f(0.0f, 1.0f, 0.0f);
                glRotatef(-renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
                glRotatef(renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
                glScalef(-f1, -f1, f1);
                glDisable(2896);
                glTranslatef(0.0f, 0.25f / f1, 0.0f);
                glDepthMask(false);
                glEnable(3042);
                glBlendFunc(770, 771);
                Tessellator& tessellator = Tessellator::instance;
                glDisable(3553);
                tessellator.startDrawingQuads();
                int i = fontrenderer->getStringWidth(s) / 2;
                tessellator.setColorRGBA_F(0.0f, 0.0f, 0.0f, 0.25f);
                tessellator.addVertex(-i - 1, -1.0, 0.0);
                tessellator.addVertex(-i - 1, 8.0, 0.0);
                tessellator.addVertex(i + 1, 8.0, 0.0);
                tessellator.addVertex(i + 1, -1.0, 0.0);
                tessellator.draw();
                glEnable(3553);
                glDepthMask(true);
                fontrenderer->drawString(s, -fontrenderer->getStringWidth(s) / 2, 0, 0x20ffffff);
                glEnable(2896);
                glDisable(3042);
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        }
    }
}

void RenderPlayer::renderSpecials(EntityPlayer* entityplayer, float f)
{
    RenderLiving::renderEquippedItems(entityplayer, f);
    ItemStack* itemstack = entityplayer->inventory->armorItemInSlot(3);
    if (itemstack != nullptr && itemstack->getItem()->shiftedIndex < 256)
    {
        glPushMatrix();
        modelBipedMain->bipedHead->postRender(0.0625f);
        if (Block::blocksList[itemstack->itemID] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[itemstack->itemID]->getRenderType()))
        {
            float f1 = 0.625f;
            glTranslatef(0.0f, -0.25f, 0.0f);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f1, -f1, f1);
        }
        renderManager->itemRenderer->renderItem(entityplayer, itemstack, 0);
        glPopMatrix();
    }
    if (entityplayer->username == "deadmau5" && loadDownloadableImageTexture(entityplayer->skinUrl, nullptr))
    {
        for (int i = 0; i < 2; i++)
        {
            float f2 = (entityplayer->prevRotationYaw + (entityplayer->rotationYaw - entityplayer->prevRotationYaw) * f) - (entityplayer->prevRenderYawOffset + (entityplayer->renderYawOffset - entityplayer->prevRenderYawOffset) * f);
            float f3 = entityplayer->prevRotationPitch + (entityplayer->rotationPitch - entityplayer->prevRotationPitch) * f;
            glPushMatrix();
            glRotatef(f2, 0.0f, 1.0f, 0.0f);
            glRotatef(f3, 1.0f, 0.0f, 0.0f);
            glTranslatef(0.375f * static_cast<float>(i * 2 - 1), 0.0f, 0.0f);
            glTranslatef(0.0f, -0.375f, 0.0f);
            glRotatef(-f3, 1.0f, 0.0f, 0.0f);
            glRotatef(-f2, 0.0f, 1.0f, 0.0f);
            float f8 = 1.333333f;
            glScalef(f8, f8, f8);
            modelBipedMain->renderEars(0.0625f);
            glPopMatrix();
        }
    }
    if (loadDownloadableImageTexture(entityplayer->playerCloakUrl, nullptr))
    {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.125f);
        double d = (entityplayer->field_20066_r + (entityplayer->field_20063_u - entityplayer->field_20066_r) * static_cast<double>(f)) - (entityplayer->prevPosX + (entityplayer->posX - entityplayer->prevPosX) * static_cast<double>(f));
        double d1 = (entityplayer->field_20065_s + (entityplayer->field_20062_v - entityplayer->field_20065_s) * static_cast<double>(f)) - (entityplayer->prevPosY + (entityplayer->posY - entityplayer->prevPosY) * static_cast<double>(f));
        double d2 = (entityplayer->field_20064_t + (entityplayer->field_20061_w - entityplayer->field_20064_t) * static_cast<double>(f)) - (entityplayer->prevPosZ + (entityplayer->posZ - entityplayer->prevPosZ) * static_cast<double>(f));
        float f11 = entityplayer->prevRenderYawOffset + (entityplayer->renderYawOffset - entityplayer->prevRenderYawOffset) * f;
        double d3 = RevisionEngine::util::MathHelper::sin((f11 * 3.141593f) / 180.0f);
        double d4 = -RevisionEngine::util::MathHelper::cos((f11 * 3.141593f) / 180.0f);
        float f13 = static_cast<float>(d1) * 10.0f;
        if (f13 < -6.0f)
        {
            f13 = -6.0f;
        }
        if (f13 > 32.0f)
        {
            f13 = 32.0f;
        }
        float f14 = static_cast<float>(d * d3 + d2 * d4) * 100.0f;
        float f15 = static_cast<float>(d * d4 - d2 * d3) * 100.0f;
        if (f14 < 0.0f)
        {
            f14 = 0.0f;
        }
        float f16 = entityplayer->prevCameraYaw + (entityplayer->cameraYaw - entityplayer->prevCameraYaw) * f;
        f13 += RevisionEngine::util::MathHelper::sin((entityplayer->prevDistanceWalkedModified + (entityplayer->distanceWalkedModified - entityplayer->prevDistanceWalkedModified) * f) * 6.0f) * 32.0f * f16;
        if (entityplayer->isSneaking())
        {
            f13 += 25.0f;
        }
        glRotatef(6.0f + f14 / 2.0f + f13, 1.0f, 0.0f, 0.0f);
        glRotatef(f15 / 2.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-f15 / 2.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        modelBipedMain->renderCloak(0.0625f);
        glPopMatrix();
    }
    ItemStack* itemstack1 = entityplayer->inventory->getCurrentItem();
    if (itemstack1 != nullptr)
    {
        // b1.7.3 has no bow-specific third-person transform. Beta therefore
        // falls through to the normal full-3D/2D branch below.
        const bool betaHeldItem = entityplayer->worldObj != nullptr && entityplayer->worldObj->isBetaWorldFeature();
        glPushMatrix();
        modelBipedMain->bipedRightArm->postRender(0.0625f);
        glTranslatef(-0.0625f, 0.4375f, 0.0625f);
        EnumAction enumaction = EnumAction::none;
        if (entityplayer->func_35205_Y() > 0)
        {
            enumaction = itemstack1->getItemUseAction();
        }
        if (itemstack1->itemID < 256 && Block::blocksList[itemstack1->itemID] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[itemstack1->itemID]->getRenderType()))
        {
            float f4 = 0.5f;
            glTranslatef(0.0f, 0.1875f, -0.3125f);
            f4 *= 0.75f;
            glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f4, -f4, f4);
        }
        else if (!betaHeldItem && itemstack1->itemID == Item::bow->shiftedIndex)
        {
            float f5 = 0.625f;
            glTranslatef(0.0f, 0.125f, 0.3125f);
            glRotatef(-20.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f5, -f5, f5);
            glRotatef(-100.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        else if (Item::itemsList[itemstack1->itemID]->isFull3D())
        {
            float f6 = 0.625f;
            if (Item::itemsList[itemstack1->itemID]->shouldRotateAroundWhenRendering())
            {
                glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
                glTranslatef(0.0f, -0.125f, 0.0f);
            }
            if (entityplayer->func_35205_Y() > 0 && enumaction == EnumAction::block)
            {
                glTranslatef(0.05f, 0.0f, -0.1f);
                glRotatef(-50.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(-10.0f, 1.0f, 0.0f, 0.0f);
                glRotatef(-60.0f, 0.0f, 0.0f, 1.0f);
            }
            glTranslatef(0.0f, 0.1875f, 0.0f);
            glScalef(f6, -f6, f6);
            glRotatef(-100.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        else
        {
            float f7 = 0.375f;
            glTranslatef(0.25f, 0.1875f, -0.1875f);
            glScalef(f7, f7, f7);
            glRotatef(60.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(20.0f, 0.0f, 0.0f, 1.0f);
        }
        if (itemstack1->getItem()->func_46058_c())
        {
            for (int j = 0; j <= 1; j++)
            {
                int k = itemstack1->getItem()->getColorFromDamage(itemstack1->getItemDamage(), j);
                float f9 = static_cast<float>(k >> 16 & 0xff) / 255.0f;
                float f10 = static_cast<float>(k >> 8 & 0xff) / 255.0f;
                float f12 = static_cast<float>(k & 0xff) / 255.0f;
                glColor4f(f9, f10, f12, 1.0f);
                renderManager->itemRenderer->renderItem(entityplayer, itemstack1, j);
            }
        }
        else
        {
            renderManager->itemRenderer->renderItem(entityplayer, itemstack1, 0);
        }
        glPopMatrix();
    }
}

void RenderPlayer::renderPlayerScale(EntityPlayer* entityplayer, float f)
{
    (void)entityplayer;
    (void)f;
    // Pocket's PlayerRenderer inherits MobRenderer::scale(), which is empty:
    // the player is rendered at the same 1.0 scale as every other mob instead
    // of Java's 0.9375 player-only shrink.
    if (util::EnvironmentMode::isPocket())
    {
        return;
    }
    float f1 = 0.9375f;
    glScalef(f1, f1, f1);
}

void RenderPlayer::drawFirstPersonHand()
{
    modelBipedMain->eating = false;
    modelBipedMain->onGround = 0.0f;
    modelBipedMain->setRotationAngles(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0625f);
    modelBipedMain->bipedRightArm->render(0.0625f);
}

void RenderPlayer::renderPlayerSleep(EntityPlayer* entityplayer, double d, double d1, double d2)
{
    if (entityplayer->isEntityAlive() && entityplayer->isPlayerSleeping())
    {
        RenderLiving::renderLivingAt(entityplayer, d + static_cast<double>(entityplayer->field_22063_x), d1 + static_cast<double>(entityplayer->field_22062_y), d2 + static_cast<double>(entityplayer->field_22061_z));
    }
    else
    {
        RenderLiving::renderLivingAt(entityplayer, d, d1, d2);
    }
}

void RenderPlayer::rotatePlayer(EntityPlayer* entityplayer, float f, float f1, float f2)
{
    if (entityplayer->isEntityAlive() && entityplayer->isPlayerSleeping())
    {
        glRotatef(entityplayer->getBedOrientationInDegrees(), 0.0f, 1.0f, 0.0f);
        glRotatef(getDeathMaxRotation(entityplayer), 0.0f, 0.0f, 1.0f);
        glRotatef(270.0f, 0.0f, 1.0f, 0.0f);
    }
    else
    {
        RenderLiving::rotateCorpse(entityplayer, f, f1, f2);
    }
}

void RenderPlayer::passSpecialRender(EntityLiving* entityliving, double d, double d1, double d2)
{
    renderName(static_cast<EntityPlayer*>(entityliving), d, d1, d2);
}

void RenderPlayer::preRenderCallback(EntityLiving* entityliving, float f)
{
    renderPlayerScale(static_cast<EntityPlayer*>(entityliving), f);
}

int RenderPlayer::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    return setArmorModel(static_cast<EntityPlayer*>(entityliving), i, f);
}

void RenderPlayer::renderEquippedItems(EntityLiving* entityliving, float f)
{
    renderSpecials(static_cast<EntityPlayer*>(entityliving), f);
}

void RenderPlayer::rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2)
{
    rotatePlayer(static_cast<EntityPlayer*>(entityliving), f, f1, f2);
}

void RenderPlayer::renderLivingAt(EntityLiving* entityliving, double d, double d1, double d2)
{
    renderPlayerSleep(static_cast<EntityPlayer*>(entityliving), d, d1, d2);
}

void RenderPlayer::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderPlayer(static_cast<EntityPlayer*>(entityliving), d, d1, d2, f, f1);
}

void RenderPlayer::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderPlayer(static_cast<EntityPlayer*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

