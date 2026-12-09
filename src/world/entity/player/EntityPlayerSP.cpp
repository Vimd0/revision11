#include "world/entity/player/EntityPlayerSP.h"

#include "world/level/block/Block.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "world/entity/DamageSource.h"
#include "client/particle/EffectRenderer.h"
#include "client/particle/EntityCrit2FX.h"
#include "client/particle/EntityPickupFX.h"
#include "world/entity/player/FoodStats.h"
#include "client/gui/screens/GuiAchievement.h"
#include "client/gui/screens/GuiBrewingStand.h"
#include "client/gui/screens/GuiChest.h"
#include "client/gui/screens/crafting/GuiCrafting.h"
#include "client/gui/screens/GuiDispenser.h"
#include "client/gui/screens/GuiEditSign.h"
#include "client/gui/screens/GuiEnchantment.h"
#include "client/gui/screens/GuiFurnace.h"
#include "client/gui/screens/crafting/GuiStonecutter.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/gui/screens/GuiWinGame.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/MovementInput.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gamemode/PlayerController.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "client/Session.h"
#include "client/sound/SoundManager.h"
#include "stats/StatBase.h"
#include "stats/StatFileWriter.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"
#include "world/level/block/entity/TileEntityDispenser.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "world/level/World.h"

#include "client/Minecraft.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

#include <cmath>
#include <string>

namespace RevisionEngine
{

EntityPlayerSP::EntityPlayerSP(client::Minecraft* minecraft, World* world, Session* session, int i) : EntityPlayer(world), movementInput(nullptr), mc(minecraft), sprintToggleTimer(0), sprintingTicksLeft(0), renderArmYaw(0.0f), renderArmPitch(0.0f), prevRenderArmYaw(0.0f), prevRenderArmPitch(0.0f)
{
    dimension = i;
    // This doesn't even work lol.
    /*if (session != nullptr && session->username != "" && session->username.length() > 0)
    {
        skinUrl = "http://s3.amazonaws.com/MinecraftSkins/" + session->username + ".png";
    }*/
    username = session->username;
}

void EntityPlayerSP::moveEntity(double d, double d1, double d2)
{
    EntityPlayer::moveEntity(d, d1, d2);
}

void EntityPlayerSP::updateEntityActionState()
{
    EntityPlayer::updateEntityActionState();
    if (movementInput != nullptr)
    {
        moveStrafing = movementInput->moveStrafe;
        moveForward = movementInput->moveForward;
        rawMoveForward = movementInput->moveForward;
        if (usesConsoleFlight() && capabilities->isFlying && capabilities->allowFlying)
        {
            float fMag = util::MathHelper::sqrt_float(movementInput->moveStrafe * movementInput->moveStrafe + movementInput->moveForward * movementInput->moveForward);
            if (fMag >= 0.1f)
            {
                const float pi = 3.1415927f;
                float yRotInput = static_cast<float>(util::MathHelper::atan2(movementInput->moveForward, movementInput->moveStrafe)) * (180.0f / pi);
                float yRotFinal = yRotInput + rotationYaw;
                float yRotSnapped = static_cast<float>(util::MathHelper::floor_float((yRotFinal / 45.0f) + 0.5f)) * 45.0f;
                float yRotDiff = yRotSnapped - yRotFinal;
                float yRotInputAdjust = yRotInput + yRotDiff;
                moveStrafing = util::MathHelper::cos(yRotInputAdjust * (pi / 180.0f)) * fMag;
                moveForward = util::MathHelper::sin(yRotInputAdjust * (pi / 180.0f)) * fMag;
            }
        }
        isJumping = movementInput->jump;
    }
    prevRenderArmYaw = renderArmYaw;
    prevRenderArmPitch = renderArmPitch;
    renderArmPitch = static_cast<float>(renderArmPitch + static_cast<double>(rotationPitch - renderArmPitch) * 0.5);
    renderArmYaw = static_cast<float>(renderArmYaw + static_cast<double>(rotationYaw - renderArmYaw) * 0.5);
}

bool EntityPlayerSP::func_44001_ad()
{
    return true;
}

void EntityPlayerSP::onLivingUpdate()
{
    if (worldObj->usesLegacyFeatureRules())
    {
        setSprinting(false);
        sprintToggleTimer = 0;
        sprintingTicksLeft = 0;
    }
    if (sprintingTicksLeft > 0)
    {
        sprintingTicksLeft--;
        if (sprintingTicksLeft == 0)
        {
            setSprinting(false);
        }
    }
    if (isSprinting())
    {
        if (flySprintTicks < 600)
        {
            flySprintTicks++;
        }
    }
    else
    {
        flySprintTicks = 0;
    }
    if (sprintToggleTimer > 0)
    {
        sprintToggleTimer--;
    }
    if (mc->playerController->func_35643_e())
    {
        posX = posZ = 0.5;
        posX = 0.0;
        posZ = 0.0;
        rotationYaw = static_cast<float>(ticksExisted) / 12.0f;
        rotationPitch = 10.0f;
        posY = 68.5;
        return;
    }
    if (!mc->statFileWriter->hasAchievementUnlocked(AchievementList::openInventory))
    {
        mc->guiAchievement->queueAchievementInformation(AchievementList::openInventory);
    }
    prevTimeInPortal = timeInPortal;
    if (inPortal)
    {
        if (!worldObj->multiplayerWorld && ridingEntity != nullptr)
        {
            mountEntity(nullptr);
        }
        if (mc->sndManager != nullptr && timeInPortal == 0.0f)
        {
            mc->sndManager->playSoundFX("portal.trigger", 1.0f, rand->nextFloat() * 0.4f + 0.8f);
        }
        timeInPortal += 0.0125f;
        if (timeInPortal >= 1.0f)
        {
            timeInPortal = 1.0f;
            if (!worldObj->multiplayerWorld)
            {
                timeUntilPortal = 10;
                if (mc->sndManager != nullptr)
                {
                    mc->sndManager->playSoundFX("portal.travel", 1.0f, rand->nextFloat() * 0.4f + 0.8f);
                }
                std::int8_t byte0 = 0;
                if (dimension == -1)
                {
                    byte0 = 0;
                }
                else
                {
                    byte0 = -1;
                }
                mc->usePortal(byte0);
                triggerAchievement(AchievementList::portal);
            }
        }
        inPortal = false;
    }
    else if (isPotionActive(Potion::confusion) && getActivePotionEffect(Potion::confusion)->getDuration() > 60)
    {
        timeInPortal += 0.006666667f;
        if (timeInPortal > 1.0f)
        {
            timeInPortal = 1.0f;
        }
    }
    else
    {
        if (timeInPortal > 0.0f)
        {
            timeInPortal -= 0.05f;
        }
        if (timeInPortal < 0.0f)
        {
            timeInPortal = 0.0f;
        }
    }
    if (timeUntilPortal > 0)
    {
        timeUntilPortal--;
    }
    bool flag = movementInput->jump;
    bool justEnabledFlight = false;
    float f = 0.8f;
    bool flag1 = movementInput->moveForward >= f;
    const bool autoJumpPending = autoJumpTicks > 0;
    if (autoJumpTicks > 0)
    {
        --autoJumpTicks;
    }
    const double moveStartX = posX;
    const double moveStartZ = posZ;
    movementInput->updatePlayerMoveState(this);
    if (autoJumpPending)
    {
        movementInput->jump = true;
        isJumping = true;
    }
    if (isUsingItem())
    {
        movementInput->moveStrafe *= 0.2f;
        movementInput->moveForward *= 0.2f;
        sprintToggleTimer = 0;
    }
    if (movementInput->sneak && ySize < 0.2f && !(usesConsoleFlight() && capabilities->isFlying))
    {
        ySize = 0.2f;
    }
    pushOutOfBlocks(posX - static_cast<double>(width) * 0.35, boundingBox->minY + 0.5, posZ + static_cast<double>(width) * 0.35);
    pushOutOfBlocks(posX - static_cast<double>(width) * 0.35, boundingBox->minY + 0.5, posZ - static_cast<double>(width) * 0.35);
    pushOutOfBlocks(posX + static_cast<double>(width) * 0.35, boundingBox->minY + 0.5, posZ - static_cast<double>(width) * 0.35);
    pushOutOfBlocks(posX + static_cast<double>(width) * 0.35, boundingBox->minY + 0.5, posZ + static_cast<double>(width) * 0.35);
    const bool legacyFeature = worldObj->usesLegacyFeatureRules();
    bool flag2 = !legacyFeature && static_cast<float>(getFoodStats()->getFoodLevel()) > 6.0f;
    if (capabilities->allowFlying)
    {
        flag2 = true;
    }
    // Lateral touch movement only sustains an existing sprint.
    const bool sprintInput = movementInput->moveForward >= f || (isSprinting() && movementInput->touchMoveStrafe != 0.0f && movementInput->touchMoveForward >= 0.0f);
    const bool canStartSprint = onGround || capabilities->isFlying;
    if (canStartSprint && !flag1 && sprintInput && !isSprinting() && flag2 && !isUsingItem() && !isPotionActive(Potion::blindness))
    {
        if (sprintToggleTimer == 0)
        {
            sprintToggleTimer = 7;
        }
        else
        {
            flySprintTicks = 0;
            if (capabilities->isFlying) sprintingTicksLeft = 0;
            setSprinting(true);
            sprintToggleTimer = 0;
        }
    }
    if (isSneaking())
    {
        sprintToggleTimer = 0;
    }
    if (isSprinting() && (!sprintInput || (isCollidedHorizontally && !usesConsoleFlight()) || !flag2))
    {
        setSprinting(false);
    }
    if (capabilities->allowFlying && !flag && movementInput->jump)
    {
        if (flyToggleTimer == 0)
        {
            flyToggleTimer = usesConsoleFlight() ? 10 : 7;
        }
        else
        {
            capabilities->isFlying = !capabilities->isFlying;
            flyToggleTimer = 0;
            justEnabledFlight = capabilities->isFlying;
        }
    }
    if (capabilities->isFlying)
    {
        // The touch D-pad provides held ascent/descent separately from the edge-triggered jump.
        const bool flyUp = (!justEnabledFlight && movementInput->jump) || movementInput->touchFlyUp;
        const bool flyDown = (!justEnabledFlight && movementInput->sneak) || movementInput->touchFlyDown;
        if (usesConsoleFlight())
        {
            if (flyDown)
            {
                motionY -= (0.15f + 0.42f);
            }
            if (flyUp)
            {
                if (isInWater() || handleLavaMovement())
                {
                    motionY += 0.15f;
                }
                else
                {
                    // Console's ascent reaches 0.42/tick
                    motionY += 0.42f;
                }
            }
        }
        else
        {
            if (flyDown)
            {
                motionY -= 0.15f;
            }
            if (flyUp)
            {
                motionY += 0.15f;
            }
        }
    }
    EntityPlayer::onLivingUpdate();
    if (mc->gameSettings->autoJump && autoJumpTicks == 0 && onGround &&
        !isRiding() && !isUsingItem() && !movementInput->sneak)
    {
        const double dx = posX - moveStartX;
        const double dz = posZ - moveStartZ;
        const double distance = std::sqrt(dx * dx + dz * dz);
        const bool crossedCell = util::MathHelper::floor_double(posX * 2.0) != util::MathHelper::floor_double(moveStartX * 2.0) || util::MathHelper::floor_double(posZ * 2.0) != util::MathHelper::floor_double(moveStartZ * 2.0);
        if (crossedCell && distance > 0.0001)
        {
            const int stepX = util::MathHelper::floor_double(posX + dx / distance);
            const int stepZ = util::MathHelper::floor_double(posZ + dz / distance);
            const double feetPosition = posY - static_cast<double>(yOffset) + static_cast<double>(ySize);
            const int feetY = util::MathHelper::floor_double(feetPosition);
            const int stepId = worldObj->getBlockId(stepX, feetY, stepZ);
            const int headId = worldObj->getBlockId(stepX, feetY + 1, stepZ);
            const int upperHeadId = worldObj->getBlockId(stepX, feetY + 2, stepZ);
            auto isSolid = [](int id)
            {
                return id > 0 && Block::blocksList[id] != nullptr && Block::blocksList[id]->blockMaterial->getIsSolid();
            };
            const bool excluded = stepId == Block::fence->blockID || stepId == Block::fenceGate->blockID || stepId == Block::stairSingle->blockID || stepId == Block::woodSingleSlab->blockID || stepId == Block::trapdoor->blockID || stepId == Block::signPost->blockID || stepId == Block::signWall->blockID || stepId == Block::netherFence->blockID || stepId == Block::web->blockID;
            const bool renderShapeExcluded = stepId > 0 && Block::blocksList[stepId] != nullptr && Block::blocksList[stepId]->getRenderType() == 10;
            if (!excluded && !renderShapeExcluded && isSolid(stepId) && !isSolid(headId) &&
                !isSolid(upperHeadId))
            {
                autoJumpTicks = 1;
            }
        }
    }
    if (onGround && capabilities->isFlying && (!usesConsoleFlight() || !capabilities->allowFlying))
    {
        capabilities->isFlying = false;
    }
}

void EntityPlayerSP::func_40182_b(int i)
{
    if (!worldObj->multiplayerWorld)
    {
        if (dimension == 1 && i == 1)
        {
            triggerAchievement(AchievementList::theEnd2);
            mc->displayGuiScreen(new GuiWinGame());
        }
        else
        {
            triggerAchievement(AchievementList::theEnd);
            if (mc->sndManager != nullptr)
            {
                mc->sndManager->playSoundFX("portal.travel", 1.0f, rand->nextFloat() * 0.4f + 0.8f);
            }
            mc->usePortal(1);
        }
    }
}

float EntityPlayerSP::getFOVMultiplier()
{
    float f = 1.0f;
    if (capabilities->isFlying)
    {
        f *= 1.1f;
    }
    f *= ((landMovementFactor * getSpeedModifier()) / speedOnGround + 1.0f) / 2.0f;
    if (isUsingItem() && getItemInUse()->itemID == Item::bow->shiftedIndex)
    {
        int i = getItemInUseDuration();
        float f1 = static_cast<float>(i) / 20.0f;
        if (f1 > 1.0f)
        {
            f1 = 1.0f;
        }
        else
        {
            f1 *= f1;
        }
        f *= 1.0f - f1 * 0.15f;
    }
    return f;
}

void EntityPlayerSP::writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    EntityPlayer::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setInteger("Score", score);
}

void EntityPlayerSP::readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    EntityPlayer::readEntityFromNBT(nbttagcompound);
    score = nbttagcompound->getInteger("Score");
}

void EntityPlayerSP::closeScreen()
{
    EntityPlayer::closeScreen();
    mc->displayGuiScreen(nullptr);
}

void EntityPlayerSP::displayGUIChest(IInventory* iinventory)
{
    mc->displayGuiScreen(new GuiChest(inventory, iinventory));
}

void EntityPlayerSP::displayWorkbenchGUI(int i, int j, int k)
{
    mc->displayGuiScreen(new GuiCrafting(inventory, mc->theWorld, i, j, k));
}

void EntityPlayerSP::displayStonecutterGUI(int i, int j, int k)
{
    mc->displayGuiScreen(new GuiStonecutter(inventory, mc->theWorld, i, j, k));
}

void EntityPlayerSP::displayGUIEnchantment(int i, int j, int k)
{
    mc->displayGuiScreen(new GuiEnchantment(inventory, mc->theWorld, i, j, k));
}

void EntityPlayerSP::displayGUIFurnace(IInventory* iinventory)
{
    mc->displayGuiScreen(new GuiFurnace(inventory, static_cast<TileEntityFurnace*>(iinventory)));
}

void EntityPlayerSP::displayGUIDispenser(IInventory* iinventory)
{
    mc->displayGuiScreen(new GuiDispenser(inventory, static_cast<TileEntityDispenser*>(iinventory)));
}

void EntityPlayerSP::displayGUIBrewingStand(IInventory* iinventory)
{
    mc->displayGuiScreen(new GuiBrewingStand(inventory, static_cast<TileEntityBrewingStand*>(iinventory)));
}

void EntityPlayerSP::displayGUIEditSign(TileEntitySign* tileentitysign)
{
    mc->displayGuiScreen(new GuiEditSign(tileentitysign));
}

void EntityPlayerSP::onCriticalHit(Entity* entity)
{
    mc->effectRenderer->addEffect(new EntityCrit2FX(worldObj, entity));
}

void EntityPlayerSP::func_40183_c(Entity* entity)
{
    mc->effectRenderer->addEffect(new EntityCrit2FX(worldObj, entity, "magicCrit"));
}

void EntityPlayerSP::onItemPickup(Entity* entity, int /*i*/)
{
    mc->effectRenderer->addEffect(new EntityPickupFX(worldObj, entity, this, -0.5f));
}

void EntityPlayerSP::sendChatMessage(const std::string& s)
{
    // Java 1.5.2 routes every chat line through the server's NetServerHandler:
    // '/' lines go to the command manager, anything else is broadcast as
    // "<Name> message". The integrated LAN host plays that server role here.
    if (!s.empty() && s[0] == '/')
    {
        mc->runCommand(s, this);
        return;
    }
    const std::string line = "<" + username + "> " + s;
    mc->broadcastChatMessage(line);
}

bool EntityPlayerSP::isSneaking()
{
    return movementInput->sneak && !sleeping && !(usesConsoleFlight() && capabilities->isFlying);
}

void EntityPlayerSP::setHealth(int i)
{
    int j = getEntityHealth() - i;
    if (j <= 0)
    {
        setEntityHealth(i);
        if (j < 0)
        {
            heartsLife = heartsHalvesLife / 2;
        }
    }
    else
    {
        naturalArmorRating = j;
        setEntityHealth(getEntityHealth());
        heartsLife = heartsHalvesLife;
        damageEntity(DamageSource::generic, j);
        hurtTime = maxHurtTime = 10;
    }
}

void EntityPlayerSP::respawnPlayer()
{
    mc->respawn(false, 0, false);
}

void EntityPlayerSP::func_6420_o()
{
}

void EntityPlayerSP::addChatMessage(const std::string& s)
{
    if (mc->ingameGUI != nullptr)
    {
        mc->ingameGUI->addChatMessageTranslate(s);
    }
}

void EntityPlayerSP::sendPlayerAbilities()
{
    if (capabilities == nullptr)
    {
        return;
    }
    // The client Packet202PlayerAbilities handler drops flight when the player is no longer allowed to fly.
    if (!capabilities->allowFlying)
    {
        capabilities->isFlying = false;
    }
}

void EntityPlayerSP::addStat(StatBase* statbase, int i)
{
    if (statbase == nullptr)
    {
        return;
    }
    if (statbase->isAchievement())
    {
        Achievement* achievement = static_cast<Achievement*>(statbase);
        if (achievement->parentAchievement == nullptr || mc->statFileWriter->hasAchievementUnlocked(achievement->parentAchievement))
        {
            if (!mc->statFileWriter->hasAchievementUnlocked(achievement))
            {
                mc->guiAchievement->queueTakenAchievement(achievement);
            }
            mc->statFileWriter->readStat(statbase, i);
        }
    }
    else
    {
        mc->statFileWriter->readStat(statbase, i);
    }
}

bool EntityPlayerSP::isBlockTranslucent(int i, int j, int k)
{
    return worldObj->isBlockNormalCube(i, j, k);
}

bool EntityPlayerSP::pushOutOfBlocks(double d, double d1, double d2)
{
    int i = RevisionEngine::util::MathHelper::floor_double(d);
    int j = RevisionEngine::util::MathHelper::floor_double(d1);
    int k = RevisionEngine::util::MathHelper::floor_double(d2);
    double d3 = d - static_cast<double>(i);
    double d4 = d2 - static_cast<double>(k);
    if (isBlockTranslucent(i, j, k) || isBlockTranslucent(i, j + 1, k))
    {
        bool flag = !isBlockTranslucent(i - 1, j, k) && !isBlockTranslucent(i - 1, j + 1, k);
        bool flag1 = !isBlockTranslucent(i + 1, j, k) && !isBlockTranslucent(i + 1, j + 1, k);
        bool flag2 = !isBlockTranslucent(i, j, k - 1) && !isBlockTranslucent(i, j + 1, k - 1);
        bool flag3 = !isBlockTranslucent(i, j, k + 1) && !isBlockTranslucent(i, j + 1, k + 1);
        std::int8_t byte0 = -1;
        double d5 = 9999.0;
        if (flag && d3 < d5)
        {
            d5 = d3;
            byte0 = 0;
        }
        if (flag1 && 1.0 - d3 < d5)
        {
            d5 = 1.0 - d3;
            byte0 = 1;
        }
        if (flag2 && d4 < d5)
        {
            d5 = d4;
            byte0 = 4;
        }
        if (flag3 && 1.0 - d4 < d5)
        {
            // Java's dead local d6 (assigned but never read) is omitted.
            byte0 = 5;
        }
        float f = 0.1f;
        if (byte0 == 0)
        {
            motionX = -f;
        }
        if (byte0 == 1)
        {
            motionX = f;
        }
        if (byte0 == 4)
        {
            motionZ = -f;
        }
        if (byte0 == 5)
        {
            motionZ = f;
        }
    }
    return false;
}

void EntityPlayerSP::setSprinting(bool flag)
{
    if (worldObj->usesLegacyFeatureRules())
    {
        flag = false;
    }
    Entity::setSprinting(flag);
    if (!flag)
    {
        sprintingTicksLeft = 0;
    }
    else
    {
        sprintingTicksLeft = 600;
    }
}

void EntityPlayerSP::setXPStats(float f, int i, int j)
{
    currentXP = f;
    totalXP = i;
    playerLevel = j;
}

} // namespace RevisionEngine

