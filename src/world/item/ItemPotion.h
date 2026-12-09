#pragma once

#include "world/item/Item.h"
#include "world/item/potion/PotionEffect.h"

#include <unordered_map>
#include <vector>

namespace RevisionEngine
{

class ItemStack;

// Potion with effects, a color and splash behavior.
class ItemPotion : public Item
{
public:
    ItemPotion(int i);

    std::vector<PotionEffect> getEffectNames(ItemStack* itemstack);
    std::vector<PotionEffect> getEffectNamesFromDamage(int i);

    int getMaxItemUseDuration(ItemStack* itemstack) override;
    EnumAction getItemUseAction(ItemStack* itemstack) override;
    int getIconFromDamage(int i) override;
    int func_46057_a(int i, int j) override;
    static bool isSplash(int i);
    int getColorFromDamage(int i, int j) override;
    bool func_46058_c() override;
    bool isEffectInstant(int i);
    std::string getItemDisplayName(ItemStack* itemstack) override;
    void addInformation(ItemStack* itemstack, std::vector<std::string>& list) override;
    bool hasEffect(ItemStack* itemstack) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

private:
    std::unordered_map<int, std::vector<PotionEffect>> idEffectNameMap;
};

} // namespace RevisionEngine
