#include "world/item/ItemPotion.h"

#include "locale/StatCollector.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/item/potion/PotionHelper.h"
#include "world/level/World.h"

namespace RevisionEngine
{

namespace
{

std::string trim(const std::string& s)
{
    std::string::size_type begin = 0;
    while (begin < s.size() && static_cast<unsigned char>(s[begin]) <= ' ')
    {
        ++begin;
    }
    std::string::size_type end = s.size();
    while (end > begin && static_cast<unsigned char>(s[end - 1]) <= ' ')
    {
        --end;
    }
    return s.substr(begin, end - begin);
}

} // namespace

ItemPotion::ItemPotion(int i) : Item(i)
{
    setMaxStackSize(1);
    setHasSubtypes(true);
    setMaxDamage(0);
}

std::vector<PotionEffect> ItemPotion::getEffectNames(ItemStack* itemstack)
{
    return getEffectNamesFromDamage(itemstack->getItemDamage());
}

std::vector<PotionEffect> ItemPotion::getEffectNamesFromDamage(int i)
{
    auto it = idEffectNameMap.find(i);
    if (it == idEffectNameMap.end())
    {
        std::vector<PotionEffect> list = PotionHelper::getPotionEffects(i, false);
        idEffectNameMap[i] = list;
        return list;
    }
    return it->second;
}

int ItemPotion::getMaxItemUseDuration(ItemStack* itemstack)
{
    (void)itemstack;
    return 32;
}

EnumAction ItemPotion::getItemUseAction(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumAction::drink;
}

int ItemPotion::getIconFromDamage(int i)
{
    return !isSplash(i) ? 140 : 154;
}

int ItemPotion::func_46057_a(int i, int j)
{
    if (j == 0)
    {
        return 141;
    }
    else
    {
        return Item::func_46057_a(i, j);
    }
}

bool ItemPotion::isSplash(int i)
{
    return (i & 0x4000) != 0;
}

int ItemPotion::getColorFromDamage(int i, int j)
{
    if (j > 0)
    {
        return 0xffffff;
    }
    else
    {
        return PotionHelper::func_40358_a(i, false);
    }
}

bool ItemPotion::func_46058_c()
{
    return true;
}

bool ItemPotion::isEffectInstant(int i)
{
    std::vector<PotionEffect> list = getEffectNamesFromDamage(i);
    if (list.empty())
    {
        return false;
    }
    for (size_t k = 0; k < list.size(); k++)
    {
        Potion* potionEffect = Potion::potionTypes[list[k].getPotionID()];
        if (potionEffect->isInstant())
        {
            return true;
        }
    }
    return false;
}

bool ItemPotion::hasEffect(ItemStack* itemstack)
{
    std::vector<PotionEffect> list = getEffectNames(itemstack);
    return !list.empty();
}

std::string ItemPotion::getItemDisplayName(ItemStack* itemstack)
{
    if (itemstack->getItemDamage() == 0)
    {
        return trim(StatCollector::translateToLocal("item.emptyPotion.name"));
    }
    std::string s;
    if (isSplash(itemstack->getItemDamage()))
    {
        s = trim(StatCollector::translateToLocal("potion.prefix.grenade")) + " ";
    }
    std::vector<PotionEffect> list = getEffectNames(itemstack);
    if (!list.empty())
    {
        std::string s1 = list[0].getEffectName() + ".postfix";
        return s + trim(StatCollector::translateToLocal(s1));
    }
    else
    {
        std::string s2 = PotionHelper::func_40359_b(itemstack->getItemDamage());
        return trim(StatCollector::translateToLocal(s2)) + " " + Item::getItemDisplayName(itemstack);
    }
}

void ItemPotion::addInformation(ItemStack* itemstack, std::vector<std::string>& list)
{
    if (itemstack->getItemDamage() == 0)
    {
        return;
    }
    std::vector<PotionEffect> list1 = getEffectNames(itemstack);
    if (!list1.empty())
    {
        for (size_t i = 0; i < list1.size(); i++)
        {
            const PotionEffect& potioneffect = list1[i];
            std::string s1 = trim(StatCollector::translateToLocal(potioneffect.getEffectName()));
            if (potioneffect.getAmplifier() > 0)
            {
                s1 = s1 + " " + trim(StatCollector::translateToLocal("potion.potency." + std::to_string(potioneffect.getAmplifier())));
            }
            if (potioneffect.getDuration() > 20)
            {
                s1 = s1 + " (" + Potion::func_40620_a(potioneffect) + ")";
            }
            if (Potion::potionTypes[potioneffect.getPotionID()]->getIsBadEffect())
            {
                list.push_back(std::string("\247") + "c" + s1);
            }
            else
            {
                list.push_back(std::string("\247") + "7" + s1);
            }
        }
    }
    else
    {
        std::string s = trim(StatCollector::translateToLocal("potion.empty"));
        list.push_back(std::string("\247") + "7" + s);
    }
}

ItemStack* ItemPotion::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (isSplash(itemstack->getItemDamage()))
    {
        if (!entityplayer->capabilities->depleteBuckets)
        {
            itemstack->stackSize--;
        }
        world->playSoundAtEntity(entityplayer, "random.bow", 0.5f, 0.4f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
        if (!world->multiplayerWorld)
        {
            world->spawnEntityInWorld(new EntityPotion(world, entityplayer, itemstack->getItemDamage()));
        }
        return itemstack;
    }
    else
    {
        entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
        return itemstack;
    }
}

ItemStack* ItemPotion::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (!entityplayer->capabilities->depleteBuckets)
    {
        itemstack->stackSize--;
    }
    if (!world->multiplayerWorld)
    {
        std::vector<PotionEffect> list = getEffectNames(itemstack);
        for (size_t i = 0; i < list.size(); i++)
        {
            entityplayer->addPotionEffect(new PotionEffect(list[i]));
        }
    }
    if (!entityplayer->capabilities->depleteBuckets)
    {
        if (itemstack->stackSize <= 0)
        {
            return new ItemStack(Item::glassBottle);
        }
        entityplayer->inventory->addItemStackToInventory(new ItemStack(Item::glassBottle));
    }
    return itemstack;
}

bool ItemPotion::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    (void)itemstack;
    (void)entityplayer;
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return false;
}

} // namespace RevisionEngine
