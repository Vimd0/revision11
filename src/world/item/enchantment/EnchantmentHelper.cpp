#include "world/item/enchantment/EnchantmentHelper.h"

#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "world/entity/DamageSource.h"
#include "world/item/enchantment/Enchantment.h"
#include "world/item/enchantment/EnchantmentData.h"
#include "world/item/enchantment/EnchantmentModifierDamage.h"
#include "world/item/enchantment/EnchantmentModifierLiving.h"
#include "world/item/enchantment/EnumEnchantmentType.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "util/weighted/WeightedRandom.h"
#include "util/weighted/WeightedRandomChoice.h"
#include "util/Random.h"

#include <cstdint>

namespace RevisionEngine
{

RevisionEngine::util::Random EnchantmentHelper::enchantmentRand;
EnchantmentModifierDamage* EnchantmentHelper::enchantmentModifierDamage = new EnchantmentModifierDamage();
EnchantmentModifierLiving* EnchantmentHelper::enchantmentModifierLiving = new EnchantmentModifierLiving();

int EnchantmentHelper::getEnchantmentLevel(int i, ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return 0;
    }
    nbt::NBTTagList* nbttaglist = itemstack->getEnchantmentTagList();
    if (nbttaglist == nullptr)
    {
        return 0;
    }
    for (int j = 0; j < nbttaglist->tagCount(); j++)
    {
        short word0 = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(j))->getShort("id");
        short word1 = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(j))->getShort("lvl");
        if (word0 == i)
        {
            return word1;
        }
    }
    return 0;
}

int EnchantmentHelper::calcItemStackEnchantability(RevisionEngine::util::Random& random, int i, int j, ItemStack* itemstack)
{
    Item* item = itemstack->getItem();
    int k = item->getItemEnchantability();
    if (k <= 0)
    {
        return 0;
    }
    if (j > 30)
    {
        j = 30;
    }
    j = 1 + (j >> 1) + random.nextInt(j + 1);
    int l = random.nextInt(5) + j;
    if (i == 0)
    {
        return (l >> 1) + 1;
    }
    if (i == 1)
    {
        return (l * 2) / 3 + 1;
    }
    else
    {
        return l;
    }
}

std::vector<EnchantmentData*> EnchantmentHelper::buildEnchantmentList(RevisionEngine::util::Random& random, ItemStack* itemstack, int i)
{
    Item* item = itemstack->getItem();
    int j = item->getItemEnchantability();
    if (j <= 0)
    {
        return std::vector<EnchantmentData*>{};
    }
    j = 1 + random.nextInt((j >> 1) + 1) + random.nextInt((j >> 1) + 1);
    int k = j + i;
    float f = ((random.nextFloat() + random.nextFloat()) - 1.0f) * 0.25f;
    int l = static_cast<int>(static_cast<float>(k) * (1.0f + f) + 0.5f);
    std::vector<EnchantmentData*> arraylist;
    std::map<int, EnchantmentData*> map = mapEnchantmentData(l, itemstack);
    if (!map.empty())
    {
        std::vector<WeightedRandomChoice*> values;
        for (const auto& kv : map)
        {
            values.push_back(kv.second);
        }
        EnchantmentData* enchantmentdata = static_cast<EnchantmentData*>(WeightedRandom::func_35733_a(random, values));
        if (enchantmentdata != nullptr)
        {
            arraylist.push_back(enchantmentdata);
            for (int i1 = l >> 1; random.nextInt(50) <= i1; i1 >>= 1)
            {
                for (auto it = map.begin(); it != map.end();)
                {
                    const int id = it->first;
                    bool flag = true;
                    for (const auto& enchantmentdata2 : arraylist)
                    {
                        if (enchantmentdata2->enchantmentobj->canApplyTogether(*Enchantment::enchantmentsList[static_cast<std::size_t>(id)]))
                        {
                            continue;
                        }
                        flag = false;
                        break;
                    }
                    if (!flag)
                    {
                        it = map.erase(it);
                    }
                    else
                    {
                        ++it;
                    }
                }
                if (!map.empty())
                {
                    std::vector<WeightedRandomChoice*> values2;
                    for (const auto& kv : map)
                    {
                        values2.push_back(kv.second);
                    }
                    EnchantmentData* enchantmentdata1 = static_cast<EnchantmentData*>(WeightedRandom::func_35733_a(random, values2));
                    arraylist.push_back(enchantmentdata1);
                }
            }
        }
    }
    return arraylist;
}

std::map<int, EnchantmentData*> EnchantmentHelper::mapEnchantmentData(int i, ItemStack* itemstack)
{
    Item* item = itemstack->getItem();
    std::map<int, EnchantmentData*> hashmap;
    const auto& aenchantment = Enchantment::enchantmentsList;
    for (int k = 0; k < static_cast<int>(aenchantment.size()); k++)
    {
        Enchantment* enchantment = aenchantment[static_cast<std::size_t>(k)];
        if (enchantment == nullptr || !enumEnchantmentTypeCanEnchantItem(enchantment->type, *item))
        {
            continue;
        }
        for (int l = enchantment->getMinLevel(); l <= enchantment->getMaxLevel(); l++)
        {
            if (i < enchantment->getMinEnchantability(l) || i > enchantment->getMaxEnchantability(l))
            {
                continue;
            }
            hashmap[enchantment->effectId] = new EnchantmentData(enchantment, l);
        }
    }
    return hashmap;
}

int EnchantmentHelper::getMaxEnchantmentLevel(int i, ItemStack* aitemstack[], int count)
{
    int j = 0;
    for (int l = 0; l < count; l++)
    {
        ItemStack* itemstack = aitemstack[l];
        int i1 = getEnchantmentLevel(i, itemstack);
        if (i1 > j)
        {
            j = i1;
        }
    }
    return j;
}

void EnchantmentHelper::applyEnchantmentModifier(IEnchantmentModifier* ienchantmentmodifier, ItemStack* itemstack)
{
    if (itemstack == nullptr)
    {
        return;
    }
    nbt::NBTTagList* nbttaglist = itemstack->getEnchantmentTagList();
    if (nbttaglist == nullptr)
    {
        return;
    }
    for (int i = 0; i < nbttaglist->tagCount(); i++)
    {
        short word0 = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(i))->getShort("id");
        short word1 = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(i))->getShort("lvl");
        if (word0 < 0 || word0 >= static_cast<int>(Enchantment::enchantmentsList.size()))
        {
            continue;
        }
        if (Enchantment::enchantmentsList[static_cast<std::size_t>(word0)] != nullptr)
        {
            ienchantmentmodifier->calculateModifier(*Enchantment::enchantmentsList[static_cast<std::size_t>(word0)], word1);
        }
    }
}

void EnchantmentHelper::applyEnchantmentModifierArray(IEnchantmentModifier* ienchantmentmodifier, ItemStack* aitemstack[], int count)
{
    for (int j = 0; j < count; j++)
    {
        ItemStack* itemstack = aitemstack[j];
        applyEnchantmentModifier(ienchantmentmodifier, itemstack);
    }
}

int EnchantmentHelper::getEnchantmentModifierDamage(InventoryPlayer* inventoryplayer, DamageSource* damagesource)
{
    enchantmentModifierDamage->damageModifier = 0;
    enchantmentModifierDamage->damageSource = damagesource;
    applyEnchantmentModifierArray(enchantmentModifierDamage, inventoryplayer->armorInventory, 4);
    if (enchantmentModifierDamage->damageModifier > 25)
    {
        enchantmentModifierDamage->damageModifier = 25;
    }
    return ((enchantmentModifierDamage->damageModifier + 1) >> 1) + enchantmentRand.nextInt((enchantmentModifierDamage->damageModifier >> 1) + 1);
}

int EnchantmentHelper::getEnchantmentModifierLiving(InventoryPlayer* inventoryplayer, EntityLiving* entityliving)
{
    enchantmentModifierLiving->livingModifier = 0;
    enchantmentModifierLiving->entityLiving = entityliving;
    applyEnchantmentModifier(enchantmentModifierLiving, inventoryplayer->getCurrentItem());
    if (enchantmentModifierLiving->livingModifier > 0)
    {
        return 1 + enchantmentRand.nextInt(enchantmentModifierLiving->livingModifier);
    }
    else
    {
        return 0;
    }
}

int EnchantmentHelper::getKnockbackModifier(InventoryPlayer* inventoryplayer, EntityLiving* entityliving)
{
    (void)entityliving;
    return getEnchantmentLevel(Enchantment::knockback->effectId, inventoryplayer->getCurrentItem());
}

int EnchantmentHelper::getFireAspectModifier(InventoryPlayer* inventoryplayer, EntityLiving* entityliving)
{
    (void)entityliving;
    return getEnchantmentLevel(Enchantment::fireAspect->effectId, inventoryplayer->getCurrentItem());
}

int EnchantmentHelper::getRespiration(InventoryPlayer* inventoryplayer)
{
    return getMaxEnchantmentLevel(Enchantment::respiration->effectId, inventoryplayer->armorInventory, 4);
}

int EnchantmentHelper::getEfficiencyModifier(InventoryPlayer* inventoryplayer)
{
    return getEnchantmentLevel(Enchantment::efficiency->effectId, inventoryplayer->getCurrentItem());
}

int EnchantmentHelper::getUnbreakingModifier(InventoryPlayer* inventoryplayer)
{
    return getEnchantmentLevel(Enchantment::unbreaking->effectId, inventoryplayer->getCurrentItem());
}

bool EnchantmentHelper::getSilkTouchModifier(InventoryPlayer* inventoryplayer)
{
    return getEnchantmentLevel(Enchantment::silkTouch->effectId, inventoryplayer->getCurrentItem()) > 0;
}

int EnchantmentHelper::getFortuneModifier(InventoryPlayer* inventoryplayer)
{
    return getEnchantmentLevel(Enchantment::fortune->effectId, inventoryplayer->getCurrentItem());
}

int EnchantmentHelper::getLootingModifier(InventoryPlayer* inventoryplayer)
{
    return getEnchantmentLevel(Enchantment::looting->effectId, inventoryplayer->getCurrentItem());
}

bool EnchantmentHelper::getAquaAffinityModifier(InventoryPlayer* inventoryplayer)
{
    return getMaxEnchantmentLevel(Enchantment::aquaAffinity->effectId, inventoryplayer->armorInventory, 4) > 0;
}

} // namespace RevisionEngine
