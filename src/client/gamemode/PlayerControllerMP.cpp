#include "client/gamemode/PlayerControllerMP.h"

#include "world/level/block/Block.h"
#include "world/level/block/StepSound.h"
#include "client/Minecraft.h"
#include "client/sound/SoundManager.h"
#include "world/entity/player/EntityClientPlayerMP.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gui/screens/GuiIngame.h"
#include "world/inventory/Container.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "network/NetClientHandler.h"
#include "network/packet/Packet102WindowClick.h"
#include "network/packet/Packet107CreativeSetSlot.h"
#include "network/packet/Packet108EnchantItem.h"
#include "network/packet/Packet14BlockDig.h"
#include "network/packet/Packet15Place.h"
#include "network/packet/Packet16BlockItemSwitch.h"
#include "network/packet/Packet7UseEntity.h"
#include "client/renderer/RenderGlobal.h"
#include "client/GameSettings.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

#include <cmath>

namespace RevisionEngine
{

PlayerControllerMP::PlayerControllerMP(client::Minecraft* minecraft, NetClientHandler* netclienthandler) : PlayerController(minecraft), currentBlockX(-1), currentBlockY(-1), currentblockZ(-1), curBlockDamageMP(0.0f), prevBlockDamageMP(0.0f), stepSoundTickCounter(0.0f), blockHitDelay(0), isHittingBlock(false), creativeMode(false), netClientHandler(netclienthandler), currentPlayerItem(0)
{
}

void PlayerControllerMP::setCreative(bool flag)
{
    creativeMode = flag;
    if (creativeMode)
    {
        PlayerControllerCreative::enableAbilities(mc->thePlayer);
    }
    else
    {
        PlayerControllerCreative::disableAbilities(mc->thePlayer);
    }
}

void PlayerControllerMP::flipPlayer(EntityPlayer* entityplayer)
{
    entityplayer->rotationYaw = -180.0F;
}

bool PlayerControllerMP::shouldDrawHUD()
{
    return !creativeMode;
}

bool PlayerControllerMP::onPlayerDestroyBlock(int i, int j, int k, int l)
{
    if (creativeMode)
    {
        return PlayerController::onPlayerDestroyBlock(i, j, k, l);
    }
    int i1 = mc->theWorld->getBlockId(i, j, k);
    bool flag = PlayerController::onPlayerDestroyBlock(i, j, k, l);
    ItemStack* itemstack = mc->thePlayer->getCurrentEquippedItem();
    if (itemstack != nullptr)
    {
        itemstack->onDestroyBlock(i1, i, j, k, mc->thePlayer);
        if (itemstack->stackSize == 0)
        {
            itemstack->onItemDestroyedByUse(mc->thePlayer);
            mc->thePlayer->destroyCurrentEquippedItem();
        }
    }
    return flag;
}

void PlayerControllerMP::clickBlock(int i, int j, int k, int l)
{
    if (creativeMode)
    {
        netClientHandler->addToSendQueue(new Packet14BlockDig(0, i, j, k, l));
        PlayerControllerCreative::clickBlockCreative(mc, this, i, j, k, l);
        blockHitDelay = (mc->gameSettings->interactionStyle == 1) ? 6 : 5;
    }
    else if (!isHittingBlock || i != currentBlockX || j != currentBlockY || k != currentblockZ)
    {
        netClientHandler->addToSendQueue(new Packet14BlockDig(0, i, j, k, l));
        int i1 = mc->theWorld->getBlockId(i, j, k);
        if (i1 > 0 && curBlockDamageMP == 0.0f)
        {
            Block::blocksList[i1]->onBlockClicked(mc->theWorld, i, j, k, mc->thePlayer);
        }
        if (i1 > 0 && Block::blocksList[i1]->blockStrength(mc->thePlayer) >= 1.0f)
        {
            onPlayerDestroyBlock(i, j, k, l);
        }
        else
        {
            isHittingBlock = true;
            currentBlockX = i;
            currentBlockY = j;
            currentblockZ = k;
            curBlockDamageMP = 0.0f;
            prevBlockDamageMP = 0.0f;
            stepSoundTickCounter = 0.0f;
        }
    }
}

void PlayerControllerMP::resetBlockRemoving()
{
    curBlockDamageMP = 0.0f;
    isHittingBlock = false;
}

void PlayerControllerMP::onPlayerDamageBlock(int i, int j, int k, int l)
{
    if (!mc->theWorld->isWithinWorldBounds(i, k))
    {
        resetBlockRemoving();
        return;
    }
    syncCurrentPlayItem();
    if (blockHitDelay > 0)
    {
        blockHitDelay--;
        return;
    }
    if (creativeMode)
    {
        blockHitDelay = (mc->gameSettings->interactionStyle == 1) ? 6 : 5;
        netClientHandler->addToSendQueue(new Packet14BlockDig(0, i, j, k, l));
        PlayerControllerCreative::clickBlockCreative(mc, this, i, j, k, l);
        return;
    }
    if (i == currentBlockX && j == currentBlockY && k == currentblockZ)
    {
        int i1 = mc->theWorld->getBlockId(i, j, k);
        if (i1 == 0)
        {
            isHittingBlock = false;
            return;
        }
        Block* block = Block::blocksList[i1];
        curBlockDamageMP += block->blockStrength(mc->thePlayer);
        if (std::fmod(stepSoundTickCounter, 4.0f) == 0.0f && block != nullptr)
        {
            mc->sndManager->playSound(block->stepSound->stepSoundDir2(), (float)i + 0.5f, (float)j + 0.5f, (float)k + 0.5f, (block->stepSound->getVolume() + 1.0f) / 8.0f, block->stepSound->getPitch() * 0.5f);
        }
        stepSoundTickCounter++;
        if (curBlockDamageMP >= 1.0f)
        {
            isHittingBlock = false;
            netClientHandler->addToSendQueue(new Packet14BlockDig(2, i, j, k, l));
            onPlayerDestroyBlock(i, j, k, l);
            curBlockDamageMP = 0.0f;
            prevBlockDamageMP = 0.0f;
            stepSoundTickCounter = 0.0f;
            blockHitDelay = (mc->gameSettings->interactionStyle == 1) ? 6 : 5;
        }
    }
    else
    {
        clickBlock(i, j, k, l);
    }
}

void PlayerControllerMP::setPartialTime(float f)
{
    if (curBlockDamageMP <= 0.0F)
    {
        mc->ingameGUI->damageGuiPartialTime = 0.0f;
        mc->renderGlobal->damagePartialTime = 0.0f;
    }
    else
    {
        float f1 = prevBlockDamageMP + (curBlockDamageMP - prevBlockDamageMP) * f;
        mc->ingameGUI->damageGuiPartialTime = f1;
        mc->renderGlobal->damagePartialTime = f1;
    }
}

float PlayerControllerMP::getBlockReachDistance()
{
    return !creativeMode ? 4.5f : 5.0f;
}

void PlayerControllerMP::onWorldChange(World* world)
{
    PlayerController::onWorldChange(world);
}

void PlayerControllerMP::updateController()
{
    syncCurrentPlayItem();
    prevBlockDamageMP = curBlockDamageMP;
    if (mc->sndManager != nullptr)
    {
        const int dimension = mc->theWorld != nullptr && mc->theWorld->worldProvider != nullptr ? mc->theWorld->worldProvider->getMusicDimension() : 0;
        mc->sndManager->playRandomMusicIfReady(dimension);
    }
}

void PlayerControllerMP::syncCurrentPlayItem()
{
    int i = mc->thePlayer->inventory->currentItem;
    if (i != currentPlayerItem)
    {
        currentPlayerItem = i;
        netClientHandler->addToSendQueue(new Packet16BlockItemSwitch(currentPlayerItem));
    }
}

bool PlayerControllerMP::onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l)
{
    if (!world->isWithinWorldBounds(i, k))
    {
        return false;
    }
    syncCurrentPlayItem();
    netClientHandler->addToSendQueue(new Packet15Place(i, j, k, l, entityplayer->inventory->getCurrentItem()));
    int i1 = world->getBlockId(i, j, k);
    if (i1 > 0 && Block::blocksList[i1]->blockActivated(world, i, j, k, entityplayer))
    {
        return true;
    }
    if (itemstack == nullptr)
    {
        return false;
    }
    if (creativeMode)
    {
        int j1 = itemstack->getItemDamage();
        int k1 = itemstack->stackSize;
        bool flag = itemstack->useItem(entityplayer, world, i, j, k, l);
        itemstack->setItemDamage(j1);
        itemstack->stackSize = k1;
        return flag;
    }
    return itemstack->useItem(entityplayer, world, i, j, k, l);
}

bool PlayerControllerMP::sendUseItem(EntityPlayer* entityplayer, World* world, ItemStack* itemstack)
{
    syncCurrentPlayItem();
    netClientHandler->addToSendQueue(new Packet15Place(-1, -1, -1, 255, entityplayer->inventory->getCurrentItem()));
    return PlayerController::sendUseItem(entityplayer, world, itemstack);
}

EntityPlayer* PlayerControllerMP::createPlayer(World* world)
{
    return new EntityClientPlayerMP(mc, world, mc->session, netClientHandler);
}

void PlayerControllerMP::attackEntity(EntityPlayer* entityplayer, Entity* entity)
{
    syncCurrentPlayItem();
    netClientHandler->addToSendQueue(new Packet7UseEntity(entityplayer->entityId, entity->entityId, 1));
    entityplayer->attackTargetEntityWithCurrentItem(entity);
}

void PlayerControllerMP::interactWithEntity(EntityPlayer* entityplayer, Entity* entity)
{
    syncCurrentPlayItem();
    netClientHandler->addToSendQueue(new Packet7UseEntity(entityplayer->entityId, entity->entityId, 0));
    entityplayer->useCurrentItemOnEntity(entity);
}

ItemStack* PlayerControllerMP::windowClick(int i, int j, int k, bool flag, EntityPlayer* entityplayer)
{
    short word0 = entityplayer->craftingInventory->func_20111_a(entityplayer->inventory);
    ItemStack* itemstack = PlayerController::windowClick(i, j, k, flag, entityplayer);
    netClientHandler->addToSendQueue(new Packet102WindowClick(i, j, k, flag, itemstack, word0));
    return itemstack;
}

void PlayerControllerMP::func_40593_a(int i, int j)
{
    netClientHandler->addToSendQueue(new Packet108EnchantItem(i, j));
}

void PlayerControllerMP::func_35637_a(ItemStack* itemstack, int i)
{
    if (creativeMode)
    {
        netClientHandler->addToSendQueue(new Packet107CreativeSetSlot(i, itemstack));
    }
}

void PlayerControllerMP::func_35639_a(ItemStack* itemstack)
{
    if (creativeMode && itemstack != nullptr)
    {
        netClientHandler->addToSendQueue(new Packet107CreativeSetSlot(-1, itemstack));
    }
}

void PlayerControllerMP::func_20086_a(int i, EntityPlayer* entityplayer)
{
    (void)i;
    (void)entityplayer;
}

void PlayerControllerMP::onStoppedUsingItem(EntityPlayer* entityplayer)
{
    syncCurrentPlayItem();
    netClientHandler->addToSendQueue(new Packet14BlockDig(5, 0, 0, 0, 255));
    PlayerController::onStoppedUsingItem(entityplayer);
}

bool PlayerControllerMP::func_35642_f()
{
    return true;
}

bool PlayerControllerMP::func_35641_g()
{
    return !creativeMode;
}

bool PlayerControllerMP::isInCreativeMode()
{
    return creativeMode;
}

bool PlayerControllerMP::extendedReach()
{
    return creativeMode;
}

} // namespace RevisionEngine