#pragma once

#include "world/item/Item.h"
#include "world/item/EnumToolMaterial.h"

namespace RevisionEngine
{

// Sword that deals extra damage and can block.
class ItemSword : public Item
{
public:
    ItemSword(int i, EnumToolMaterial enumtoolmaterial);

    bool isFull3D() override;
    EnumAction getItemUseAction(ItemStack* itemstack) override;
    int getMaxItemUseDuration(ItemStack* itemstack) override;
    int getItemEnchantability() override;
    float getStrVsBlock(ItemStack* itemstack, Block* block) override;
    bool hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving* entityliving1) override;
    bool onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving) override;
    int getDamageVsEntity(Entity* entity) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    bool canHarvestBlock(Block* block) override;

private:
    int weaponDamage;
    const EnumToolMaterial field_40439_b;
};

} // namespace RevisionEngine
