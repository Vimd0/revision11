#include "world/item/ItemFood.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/FoodStats.h"
#include "world/item/ItemStack.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/World.h"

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

ItemStack* ItemFood::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (BetaContent::isBetaWorld(world))
    {
        // Beta 1.7.3 food is consumed instantly and restores hearts directly.
        // Its golden apple is the old 42-point healing item, not the later short regeneration variant.
        if (!entityplayer->canEat(false))
        {
            return itemstack;
        }
        itemstack->stackSize--;
        entityplayer->heal(this == Item::appleGold ? 42 : (this == Item::bowlSoup ? 10 : healAmount));
        return itemstack;
    }
    if (entityplayer->canEat(alwaysEdible))
    {
        entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
    }
    return itemstack;
}

int ItemFood::getItemStackLimit()
{
    return BetaContent::isCurrentWorldBeta() ? 1 : Item::getItemStackLimit();
}

int ItemFood::getIconFromDamage(int i)
{
    if (this == Item::porkCooked && BetaContent::isCurrentWorldBeta())
    {
        return Item::beefCooked->getIconFromDamage(i);
    }
    return Item::getIconFromDamage(i);
}

ItemStack* ItemFood::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    itemstack->stackSize--;
    if (world->usesLegacyFeatureRules())
    {
        // Beta/Pocket food never touches the hunger bar. Pocket keeps the
        // normal eat animation, but both modes restore hearts on completion.
        entityplayer->heal(this == Item::appleGold ? 42 : (this == Item::bowlSoup ? 10 : healAmount));
        world->playSoundAtEntity(entityplayer, "random.burp", 0.5f, world->rand->nextFloat() * 0.1f + 0.9f);
        return itemstack;
    }
    entityplayer->getFoodStats()->addStatsFrom(this);
    world->playSoundAtEntity(entityplayer, "random.burp", 0.5f, world->rand->nextFloat() * 0.1f + 0.9f);
    if (!world->multiplayerWorld && potionId > 0 && world->rand->nextFloat() < potionEffectProbability)
    {
        entityplayer->addPotionEffect(new PotionEffect(potionId, potionDuration * 20, potionAmplifier));
    }
    return itemstack;
}

} // namespace RevisionEngine
