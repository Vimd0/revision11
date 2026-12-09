#include "client/gamemode/PlayerController.h"

#include "world/level/block/Block.h"
#include "world/inventory/Container.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/GameSettings.h"

#include <cstddef>

namespace RevisionEngine
{

PlayerController::PlayerController(client::Minecraft* minecraft) : mc(minecraft), isInTestMode(false)
{
}

void PlayerController::onWorldChange(World*)
{
}

bool PlayerController::onPlayerDestroyBlock(int i, int j, int k, int)
{
    World* world = mc->theWorld;
    if (world == nullptr || !world->isWithinWorldBounds(i, k))
    {
        return false;
    }
    // Console parity: the map's bedrock shell is not mineable, not even in creative.
    if (world->isUnbreakableBedrock(i, j, k))
    {
        return false;
    }
    Block* block = Block::blocksList[static_cast<std::size_t>(world->getBlockId(i, j, k))];
    if (block == nullptr)
    {
        return false;
    }
    world->playAuxSFX(2001, i, j, k, block->blockID + world->getBlockMetadata(i, j, k) * 256);
    int i1 = world->getBlockMetadata(i, j, k);
    bool flag = world->setBlockWithNotify(i, j, k, 0);
    if (block != nullptr && flag)
    {
        block->onBlockDestroyedByPlayer(world, i, j, k, i1);
        if (mc == nullptr || mc->gameSettings == nullptr || mc->gameSettings->vibration)
        {
            platform::AppPlatform::get().vibrate(24);
        }
    }
    return flag;
}

void PlayerController::setPartialTime(float)
{
}

bool PlayerController::sendUseItem(EntityPlayer* entityplayer, World* world, ItemStack* itemstack)
{
    int i = itemstack->stackSize;
    ItemStack* itemstack1 = itemstack->useItemRightClick(world, entityplayer);
    if (itemstack1 != itemstack || itemstack1 != nullptr && itemstack1->stackSize != i)
    {
        entityplayer->inventory->mainInventory[static_cast<std::size_t>(entityplayer->inventory->currentItem)] = itemstack1;
        if (itemstack1->stackSize == 0)
        {
            entityplayer->inventory->mainInventory[static_cast<std::size_t>(entityplayer->inventory->currentItem)] = nullptr;
        }
        return true;
    }
    else
    {
        return false;
    }
}

void PlayerController::flipPlayer(EntityPlayer*)
{
}

void PlayerController::updateController()
{
}

void PlayerController::func_6473_b(EntityPlayer* entityplayer)
{
    PlayerControllerCreative::disableAbilities(entityplayer);
}

EntityPlayer* PlayerController::createPlayer(World* world)
{
    return new EntityPlayerSP(mc, world, mc->session, world->worldProvider->worldType);
}

void PlayerController::interactWithEntity(EntityPlayer* entityplayer, Entity* entity)
{
    entityplayer->useCurrentItemOnEntity(entity);
}

void PlayerController::attackEntity(EntityPlayer* entityplayer, Entity* entity)
{
    entityplayer->attackTargetEntityWithCurrentItem(entity);
}

ItemStack* PlayerController::windowClick(int , int j, int k, bool flag, EntityPlayer* entityplayer)
{
    return entityplayer->craftingInventory->slotClick(j, k, flag, entityplayer);
}

void PlayerController::func_20086_a(int , EntityPlayer* entityplayer)
{
    entityplayer->craftingInventory->onCraftGuiClosed(entityplayer);
    entityplayer->craftingInventory = entityplayer->inventorySlots;
}

void PlayerController::func_40593_a(int , int )
{
}

bool PlayerController::func_35643_e()
{
    return false;
}

void PlayerController::onStoppedUsingItem(EntityPlayer* entityplayer)
{
    entityplayer->stopUsingItem();
}

bool PlayerController::func_35642_f()
{
    return false;
}

bool PlayerController::func_35641_g()
{
    return true;
}

bool PlayerController::isInCreativeMode()
{
    return false;
}

bool PlayerController::extendedReach()
{
    return false;
}

void PlayerController::func_35637_a(ItemStack*, int )
{
}

void PlayerController::func_35639_a(ItemStack*)
{
}

} // namespace RevisionEngine

