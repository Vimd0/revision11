#include "world/item/ItemBow.h"

#include "world/item/enchantment/Enchantment.h"
#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemQuiver.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemBow::ItemBow(int i) : Item(i)
{
    maxStackSize = 1;
    setMaxDamage(384);
}

int ItemBow::getMaxItemUseDuration(ItemStack* itemstack)
{
    (void)itemstack;
    return 0x11940;
}

EnumAction ItemBow::getItemUseAction(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumAction::bow;
}

int ItemBow::getItemEnchantability()
{
    return 1;
}

ItemStack* ItemBow::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    if (BetaContent::isBetaWorld(world))
    {
        if (ItemQuiver::consumeArrow(entityplayer->inventory))
        {
            world->playSoundAtEntity(entityplayer, "random.bow", 1.0f, 1.0f / (Item::itemRand.nextFloat() * 0.4f + 0.8f));
            if (!world->multiplayerWorld)
            {
                world->spawnEntityInWorld(new EntityArrow(world, entityplayer, 1.0f));
            }
        }
        return itemstack;
    }
    if (entityplayer->capabilities->depleteBuckets || ItemQuiver::hasArrow(entityplayer->inventory))
    {
        entityplayer->setItemInUse(itemstack, getMaxItemUseDuration(itemstack));
    }
    return itemstack;
}

ItemStack* ItemBow::onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    (void)world;
    (void)entityplayer;
    return itemstack;
}

void ItemBow::onPlayerStoppedUsing(ItemStack* itemstack, World* world, EntityPlayer* entityplayer, int i)
{
    bool flag = entityplayer->capabilities->depleteBuckets || EnchantmentHelper::getEnchantmentLevel(Enchantment::field_46042_v->effectId, itemstack) > 0;
    if (flag || ItemQuiver::hasArrow(entityplayer->inventory))
    {
        int j = getMaxItemUseDuration(itemstack) - i;
        float f = static_cast<float>(j) / 20.0f;
        f = (f * f + f * 2.0f) / 3.0f;
        if (static_cast<double>(f) < 0.10000000000000001)
        {
            return;
        }
        if (f > 1.0f)
        {
            f = 1.0f;
        }
        // The draw strength reaches the EntityArrow ctor, which launches at
        // (f * 2.0F) * 1.5F = f * 3.0F net speed (full power 3.0 at f == 1.0F).
        EntityArrow* entityarrow = new EntityArrow(world, entityplayer, f * 2.0f);
        if (f == 1.0f && !BetaContent::isBetaWorld(world) && !PocketContent::isPocketWorld(world))
        {
            entityarrow->arrowCritical = true;
        }
        int k = EnchantmentHelper::getEnchantmentLevel(Enchantment::field_46045_s->effectId, itemstack);
        if (k > 0)
        {
            entityarrow->func_46024_b(entityarrow->func_46025_l() + static_cast<double>(k) * 0.5 + 0.5);
        }
        int l = EnchantmentHelper::getEnchantmentLevel(Enchantment::field_46044_t->effectId, itemstack);
        if (l > 0)
        {
            entityarrow->func_46023_b(l);
        }
        const int flame = EnchantmentHelper::getEnchantmentLevel(Enchantment::field_46043_u->effectId, itemstack);
        if (flame > 0)
        {
            entityarrow->setFire(100);
        }
        // Any enchantment on the bow selects the secondary arrow texture.
        entityarrow->fromEnchantedBow = EnchantmentHelper::getEnchantmentLevel(Enchantment::field_46042_v->effectId, itemstack) > 0 || k > 0 || l > 0 || flame > 0;
        itemstack->damageItem(1, entityplayer);
        world->playSoundAtEntity(entityplayer, "random.bow", 1.0f, 1.0f / (Item::itemRand.nextFloat() * 0.4f + 1.2f) + f * 0.5f);
        if (!flag)
        {
            ItemQuiver::consumeArrow(entityplayer->inventory);
        }
        // Creative arrows stay player-owned so they can be collected and
        // discarded by EntityArrow's creative pickup path.
        else if (!entityplayer->capabilities->depleteBuckets)
        {
            entityarrow->doesArrowBelongToPlayer = false;
        }
        if (!world->multiplayerWorld)
        {
            world->spawnEntityInWorld(entityarrow);
        }
    }
}

} // namespace RevisionEngine

