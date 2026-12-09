#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;
class World;

// Food that restores hunger, saturation and health.
class ItemFood : public Item
{
public:
    const int field_35430_a;

    ItemFood(int i, int j, float f, bool flag);
    ItemFood(int i, int j, bool flag);

    int getMaxItemUseDuration(ItemStack* itemstack) override;
    EnumAction getItemUseAction(ItemStack* itemstack) override;
    int getItemStackLimit() override;
    int getIconFromDamage(int i) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    int getHealAmount();
    float getSaturationModifier();
    bool getIsWolfsFavoriteMeat();
    ItemFood* setPotionEffect(int i, int j, int k, float f);
    ItemFood* setAlwaysEdible();
    Item* setItemName(const std::string& s) override;

private:
    const int healAmount;
    const float saturationModifier;
    const bool isWolfsFavoriteMeat;
    bool alwaysEdible;
    int potionId;
    int potionDuration;
    int potionAmplifier;
    float potionEffectProbability;
};

} // namespace RevisionEngine
