#include "item/ItemFood.h"

#include "entity/EntityPlayer.h"
#include "entity/FoodStats.h"
#include "item/ItemStack.h"
#include "potion/Potion.h"
#include "potion/PotionEffect.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemFood::ItemFood(int i, int j, float f, bool flag) : Item(i), field_35430_a(32), healAmount(j), isWolfsFavoriteMeat(flag), saturationModifier(f)
{
    alwaysEdible = false;
    potionId = 0;
    potionDuration = 0;
    potionAmplifier = 0;
    potionEffectProbability = 0.0f;
}

ItemFood::ItemFood(int i, int j, bool flag) : ItemFood(i, j, 0.6f, flag)
{
}

int ItemFood::getMaxItemUseDuration(ItemStack* itemstack)
{
    (void)itemstack;
    return 32;
}

EnumAction ItemFood::getItemUseAction(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumAction::eat;
}

int ItemFood::getHealAmount()
{
    return healAmount;
}

float ItemFood::getSaturationModifier()
{
    return saturationModifier;
}

bool ItemFood::getIsWolfsFavoriteMeat()
{
    return isWolfsFavoriteMeat;
}

ItemFood* ItemFood::setPotionEffect(int i, int j, int k, float f)
{
    potionId = i;
    potionDuration = j;
    potionAmplifier = k;
    potionEffectProbability = f;
    return this;
}

ItemFood* ItemFood::setAlwaysEdible()
{
    alwaysEdible = true;
    return this;
}

Item* ItemFood::setItemName(const std::string& s)
{
    return Item::setItemName(s);
}

ItemStack* ItemFood::onItemRightClick(ItemStack* itemstack, World*, EntityPlayer* entityplayer)
{
    if (entityplayer->canEat(alwaysEdible))
    {
        entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
    }
    return itemstack;
}

ItemStack* ItemFood::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    itemstack->stackSize--;
    entityplayer->getFoodStats()->addStatsFrom(this);
    world->playSoundAtEntity(entityplayer, "random.burp", 0.5f, world->rand->nextFloat() * 0.1f + 0.9f);
    if (!world->multiplayerWorld && potionId > 0 && world->rand->nextFloat() < potionEffectProbability)
    {
        entityplayer->addPotionEffect(new PotionEffect(potionId, potionDuration * 20, potionAmplifier));
    }
    return itemstack;
}

} // namespace RevisionEngine
