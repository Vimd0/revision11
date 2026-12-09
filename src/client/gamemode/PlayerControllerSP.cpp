#include "client/gamemode/PlayerControllerSP.h"

#include "client/Minecraft.h"
#include "client/GameSettings.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gui/screens/GuiIngame.h"
#include "world/item/ItemStack.h"
#include "client/sound/SoundManager.h"
#include "client/renderer/RenderGlobal.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"

#include "client/Minecraft.h"

#include <cstddef>

namespace RevisionEngine
{

PlayerControllerSP::PlayerControllerSP(client::Minecraft* minecraft) : PlayerController(minecraft), curBlockX(-1), curBlockY(-1), curBlockZ(-1), curBlockDamage(0.0f), prevBlockDamage(0.0f), blockDestroySoundCounter(0.0f), blockHitWait(0)
{
}

void PlayerControllerSP::flipPlayer(EntityPlayer* entityplayer)
{
    entityplayer->rotationYaw = -180.0f;
}

bool PlayerControllerSP::shouldDrawHUD()
{
    return true;
}

bool PlayerControllerSP::onPlayerDestroyBlock(int i, int j, int k, int l)
{
    int i1 = mc->theWorld->getBlockId(i, j, k);
    int j1 = mc->theWorld->getBlockMetadata(i, j, k);
    bool flag = PlayerController::onPlayerDestroyBlock(i, j, k, l);
    ItemStack* itemstack = mc->thePlayer->getCurrentEquippedItem();
    bool flag1 = mc->thePlayer->canHarvestBlock(Block::blocksList[static_cast<std::size_t>(i1)]);
    if (itemstack != nullptr)
    {
        itemstack->onDestroyBlock(i1, i, j, k, mc->thePlayer);
        if (itemstack->stackSize == 0)
        {
            itemstack->onItemDestroyedByUse(mc->thePlayer);
            mc->thePlayer->destroyCurrentEquippedItem();
        }
    }
    if (flag && flag1)
    {
        Block::blocksList[static_cast<std::size_t>(i1)]->harvestBlock(mc->theWorld, mc->thePlayer, i, j, k, j1);
    }
    return flag;
}

void PlayerControllerSP::clickBlock(int i, int j, int k, int l)
{
    if (!mc->theWorld->isWithinWorldBounds(i, k) || !mc->thePlayer->canPlayerEdit(i, j, k))
    {
        return;
    }
    mc->theWorld->onBlockHit(mc->thePlayer, i, j, k, l);
    int i1 = mc->theWorld->getBlockId(i, j, k);
    if (i1 > 0 && curBlockDamage == 0.0f)
    {
        Block::blocksList[static_cast<std::size_t>(i1)]->onBlockClicked(mc->theWorld, i, j, k, mc->thePlayer);
    }
    if (i1 > 0 && Block::blocksList[static_cast<std::size_t>(i1)]->blockStrength(mc->thePlayer) >= 1.0f)
    {
        onPlayerDestroyBlock(i, j, k, l);
    }
}

void PlayerControllerSP::resetBlockRemoving()
{
    curBlockDamage = 0.0f;
    blockHitWait = 0;
}

void PlayerControllerSP::onPlayerDamageBlock(int i, int j, int k, int l)
{
    if (!mc->theWorld->isWithinWorldBounds(i, k))
    {
        resetBlockRemoving();
        return;
    }
    if (blockHitWait > 0)
    {
        blockHitWait--;
        return;
    }
    if (i != curBlockX || j != curBlockY || k != curBlockZ)
    {
        curBlockDamage = 0.0f;
        blockDestroySoundCounter = 0.0f;
        curBlockX = i;
        curBlockY = j;
        curBlockZ = k;
    }
    int i1 = mc->theWorld->getBlockId(i, j, k);
    if (!mc->thePlayer->canPlayerEdit(i, j, k))
    {
        return;
    }
    if (i1 == 0)
    {
        return;
    }
    Block* block = Block::blocksList[static_cast<std::size_t>(i1)];
    curBlockDamage += block->blockStrength(mc->thePlayer);
    if (static_cast<int>(blockDestroySoundCounter) % 4 == 0 && block != nullptr)
    {
        if (mc->sndManager != nullptr)
        {
            mc->sndManager->playSound(block->stepSound->stepSoundDir2(), static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, (block->stepSound->getVolume() + 1.0f) / 8.0f, block->stepSound->getPitch() * 0.5f);
        }
    }
    blockDestroySoundCounter++;
    if (curBlockDamage >= 1.0f)
    {
        onPlayerDestroyBlock(i, j, k, l);
        curBlockDamage = 0.0f;
        prevBlockDamage = 0.0f;
        blockDestroySoundCounter = 0.0f;
        blockHitWait = 6;
    }
}

void PlayerControllerSP::setPartialTime(float f)
{
    if (curBlockDamage <= 0.0f)
    {
        mc->renderGlobal->damagePartialTime = 0.0f;
        if (mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->damageGuiPartialTime = 0.0f;
        }
    }
    else
    {
        float f1 = prevBlockDamage + (curBlockDamage - prevBlockDamage) * f;
        mc->renderGlobal->damagePartialTime = f1;
        if (mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->damageGuiPartialTime = f1;
        }
    }
}

float PlayerControllerSP::getBlockReachDistance()
{
    return mc->gameSettings->interactionStyle == 1 ? 4.5f : 4.0f;
}

void PlayerControllerSP::onWorldChange(World* world)
{
    PlayerController::onWorldChange(world);
    // ItemInWorldManager.initializeGameType (1.5.2): a freshly loaded world
    // applies its persisted game type to the player's capabilities.
    // Without this a creative world loads with survival abilities.
    if (world != nullptr && world->getWorldInfo() != nullptr && mc->thePlayer != nullptr && mc->thePlayer->capabilities != nullptr)
    {
        const int gameType = world->getWorldInfo()->getGameType();
        if (gameType == 1)
        {
            PlayerControllerCreative::enableAbilities(mc->thePlayer);
        }
    }
}

EntityPlayer* PlayerControllerSP::createPlayer(World* world)
{
    EntityPlayer* entityplayer = PlayerController::createPlayer(world);
    return entityplayer;
}

void PlayerControllerSP::updateController()
{
    prevBlockDamage = curBlockDamage;
    if (mc->sndManager != nullptr)
    {
        const int dimension = mc->theWorld != nullptr && mc->theWorld->worldProvider != nullptr ? mc->theWorld->worldProvider->getMusicDimension() : 0;
        mc->sndManager->playRandomMusicIfReady(dimension);
    }
}

bool PlayerControllerSP::onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l)
{
    if (!world->isWithinWorldBounds(i, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    if (i1 > 0 && Block::blocksList[static_cast<std::size_t>(i1)]->blockActivated(world, i, j, k, entityplayer))
    {
        return true;
    }
    if (itemstack == nullptr)
    {
        return false;
    }
    else
    {
        return itemstack->useItem(entityplayer, world, i, j, k, l);
    }
}

bool PlayerControllerSP::func_35642_f()
{
    return true;
}

} // namespace RevisionEngine

