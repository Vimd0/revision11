#include "world/item/ItemSword.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

ItemSword::ItemSword(int i, EnumToolMaterial enumtoolmaterial) : Item(i), field_40439_b(enumtoolmaterial)
{
    maxStackSize = 1;
    setMaxDamage(enumToolMaterialMaxUses(enumtoolmaterial));
    weaponDamage = 4 + enumToolMaterialDamageVsEntity(enumtoolmaterial);
}

bool ItemSword::isFull3D()
{
    return true;
}

EnumAction ItemSword::getItemUseAction(ItemStack* itemstack)
{
    (void)itemstack;
    return BetaContent::isCurrentWorldBeta() || PocketContent::isCurrentWorldPocket() ? EnumAction::none : EnumAction::block;
}

int ItemSword::getMaxItemUseDuration(ItemStack* itemstack)
{
    (void)itemstack;
    return 0x11940;
}

int ItemSword::getItemEnchantability()
{
    return enumToolMaterialEnchantability(field_40439_b);
}

float ItemSword::getStrVsBlock(ItemStack* itemstack, Block* block)
{
    (void)itemstack;
    return block->blockID != Block::web->blockID ? 1.5f : 15.0f;
}

bool ItemSword::hitEntity(ItemStack* itemstack, EntityLiving*, EntityLiving* entityliving1)
{
    itemstack->damageItem(1, entityliving1);
    return true;
}

bool ItemSword::onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    itemstack->damageItem(2, entityliving);
    return true;
}

int ItemSword::getDamageVsEntity(Entity* entity)
{
    (void)entity;
    return weaponDamage;
}

ItemStack* ItemSword::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    (void)entityplayer;
    if (!BetaContent::isBetaWorld(world) && !PocketContent::isPocketWorld(world))
    {
        entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
    }
    return itemstack;
}

bool ItemSword::canHarvestBlock(Block* block)
{
    return block->blockID == Block::web->blockID;
}

} // namespace RevisionEngine
