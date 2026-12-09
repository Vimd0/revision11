#pragma once

#include <map>
#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
class NBTTagList;
}

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class DamageSource;
class EnchantmentData;
class EnchantmentModifierDamage;
class EnchantmentModifierLiving;
class EntityLiving;
class IEnchantmentModifier;
class InventoryPlayer;
class ItemStack;
// Helpers that apply enchantments to damage and drops.
class EnchantmentHelper
{
public:
    static int getEnchantmentLevel(int i, ItemStack* itemstack);
    static int calcItemStackEnchantability(RevisionEngine::util::Random& random, int i, int j, ItemStack* itemstack);
    static std::vector<EnchantmentData*> buildEnchantmentList(RevisionEngine::util::Random& random, ItemStack* itemstack, int i);
    static std::map<int, EnchantmentData*> mapEnchantmentData(int i, ItemStack* itemstack);

    static int getEnchantmentModifierDamage(InventoryPlayer* inventoryplayer, DamageSource* damagesource);
    static int getEnchantmentModifierLiving(InventoryPlayer* inventoryplayer, EntityLiving* entityliving);
    static int getKnockbackModifier(InventoryPlayer* inventoryplayer, EntityLiving* entityliving);
    static int getFireAspectModifier(InventoryPlayer* inventoryplayer, EntityLiving* entityliving);
    static int getRespiration(InventoryPlayer* inventoryplayer);
    static int getEfficiencyModifier(InventoryPlayer* inventoryplayer);
    static int getUnbreakingModifier(InventoryPlayer* inventoryplayer);
    static bool getSilkTouchModifier(InventoryPlayer* inventoryplayer);
    static int getFortuneModifier(InventoryPlayer* inventoryplayer);
    static int getLootingModifier(InventoryPlayer* inventoryplayer);
    static bool getAquaAffinityModifier(InventoryPlayer* inventoryplayer);

    static RevisionEngine::util::Random enchantmentRand;
    static EnchantmentModifierDamage* enchantmentModifierDamage;
    static EnchantmentModifierLiving* enchantmentModifierLiving;

private:
    static int getMaxEnchantmentLevel(int i, ItemStack* aitemstack[], int count);
    static void applyEnchantmentModifier(IEnchantmentModifier* ienchantmentmodifier, ItemStack* itemstack);
    static void applyEnchantmentModifierArray(IEnchantmentModifier* ienchantmentmodifier, ItemStack* aitemstack[], int count);
};

} // namespace RevisionEngine
