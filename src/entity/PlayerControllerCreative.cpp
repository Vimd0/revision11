#include "entity/PlayerControllerCreative.h"

#include "block/Block.h"
#include "entity/EntityPlayer.h"
#include "inventory/InventoryPlayer.h"
#include "item/ItemStack.h"
#include "entity/PlayerCapabilities.h"
#include "common/Session.h"
#include "common/SoundManager.h"
#include "util/GameSettings.h"
#include "world/World.h"
#include "world/WorldProvider.h"

#include "client/Minecraft.h"

#include <cstddef>

namespace RevisionEngine
{

PlayerControllerCreative::PlayerControllerCreative(client::Minecraft* minecraft) : PlayerController(minecraft), field_35647_c(0)
{
    isInTestMode = true;
}

void PlayerControllerCreative::enableAbilities(EntityPlayer* entityplayer)
{
    entityplayer->capabilities->allowFlying = true;
    entityplayer->capabilities->depleteBuckets = true;
    entityplayer->capabilities->disableDamage = true;
    entityplayer->capabilities->allowEdit = true;
}

void PlayerControllerCreative::disableAbilities(EntityPlayer* entityplayer)
{
    entityplayer->capabilities->allowFlying = false;
    entityplayer->capabilities->isFlying = false;
    entityplayer->capabilities->depleteBuckets = false;
    entityplayer->capabilities->disableDamage = false;
    // Java 1.5.2 ItemInWorldManager.notSetCreativeMode leaves allowEdit alone;
    // only adventure mode would ever clear it.
}

void PlayerControllerCreative::updateController()
{
    if (mc->sndManager != nullptr)
    {
        int dimension = 0;
        if (mc->theWorld != nullptr && mc->theWorld->worldProvider != nullptr)
        {
            dimension = mc->theWorld->worldProvider->worldType;
        }
        mc->sndManager->playRandomMusicIfReady(dimension);
    }
}

void PlayerControllerCreative::func_6473_b(EntityPlayer* entityplayer)
{
    enableAbilities(entityplayer);
    /*for (int i = 0; i < 9; i++)
    {
        if (entityplayer->inventory->mainInventory[i] == nullptr)
        {
            if (static_cast<std::size_t>(i) < Session::registeredBlocksList.size() && Session::registeredBlocksList[i] != nullptr)
            {
                entityplayer->inventory->mainInventory[i] = new ItemStack(Session::registeredBlocksList[i]);
            }
        }
    }*/
}

void PlayerControllerCreative::clickBlockCreative(client::Minecraft* minecraft, PlayerController* playercontroller, int i, int j, int k, int l)
{
    if (!minecraft->theWorld->isWithinWorldBounds(i, k))
    {
        return;
    }
    minecraft->theWorld->onBlockHit(minecraft->thePlayer, i, j, k, l);
    playercontroller->onPlayerDestroyBlock(i, j, k, l);
}

bool PlayerControllerCreative::onPlayerRightClick(EntityPlayer* entityplayer, World* world, ItemStack* itemstack, int i, int j, int k, int l)
{
    if (!world->isWithinWorldBounds(i, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    if (i1 > 0 && Block::blocksList[static_cast<std::size_t>(i1)] != nullptr &&
        Block::blocksList[static_cast<std::size_t>(i1)]->blockActivated(world, i, j, k, entityplayer))
    {
        return true;
    }
    if (itemstack == nullptr)
    {
        return false;
    }
    int j1 = itemstack->getItemDamage();
    int k1 = itemstack->stackSize;
    bool flag = itemstack->useItem(entityplayer, world, i, j, k, l);
    itemstack->setItemDamage(j1);
    itemstack->stackSize = k1;
    return flag;
}

void PlayerControllerCreative::clickBlock(int i, int j, int k, int l)
{
    clickBlockCreative(mc, this, i, j, k, l);
    field_35647_c = (mc->gameSettings->interactionStyle == 1) ? 6 : 5;
}

void PlayerControllerCreative::onPlayerDamageBlock(int i, int j, int k, int l)
{
    field_35647_c--;
    if (field_35647_c <= 0)
    {
        field_35647_c = (mc->gameSettings->interactionStyle == 1) ? 6 : 5;
        clickBlockCreative(mc, this, i, j, k, l);
    }
}

void PlayerControllerCreative::resetBlockRemoving()
{
}

bool PlayerControllerCreative::shouldDrawHUD()
{
    return false;
}

float PlayerControllerCreative::getBlockReachDistance()
{
    return 5.0f;
}

bool PlayerControllerCreative::func_35641_g()
{
    return false;
}

bool PlayerControllerCreative::isInCreativeMode()
{
    return true;
}

bool PlayerControllerCreative::extendedReach()
{
    return true;
}

} // namespace RevisionEngine

