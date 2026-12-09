#include "world/item/ItemStack.h"

#include "world/level/block/Block.h"
#include "world/item/enchantment/Enchantment.h"
#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/item/Item.h"
#include "stats/StatList.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"

#include <cstdint>
#include <string>

namespace RevisionEngine
{
using RevisionEngine::nbt::NBTTagCompound;
using RevisionEngine::nbt::NBTTagList;

ItemStack::ItemStack(Block* block) : ItemStack(block, 1)
{
}

ItemStack::ItemStack(Block* block, int i) : ItemStack(block->blockID, i, 0)
{
}

ItemStack::ItemStack(Block* block, int i, int j) : ItemStack(block->blockID, i, j)
{
}

ItemStack::ItemStack(Item* item) : ItemStack(item->shiftedIndex, 1, 0)
{
}

ItemStack::ItemStack(Item* item, int i) : ItemStack(item->shiftedIndex, i, 0)
{
}

ItemStack::ItemStack(Item* item, int i, int j) : ItemStack(item->shiftedIndex, i, j)
{
}

ItemStack::ItemStack(int i, int j, int k) : stackSize(0), animationsToGo(0), itemID(i), stackTagCompound(nullptr), itemDamage(k), itemFrame(nullptr)
{
    stackSize = j;
}

ItemStack::~ItemStack()
{
    delete stackTagCompound;
}

ItemStack::ItemStack() : stackSize(0), animationsToGo(0), itemID(0), stackTagCompound(nullptr), itemDamage(0), itemFrame(nullptr)
{
}

ItemStack* ItemStack::loadItemStackFromNBT(NBTTagCompound* nbttagcompound)
{
    ItemStack* itemstack = new ItemStack();
    itemstack->readFromNBT(nbttagcompound);
    return itemstack->getItem() == nullptr ? nullptr : itemstack;
}

ItemStack* ItemStack::splitStack(int i)
{
    ItemStack* itemstack = new ItemStack(itemID, i, itemDamage);
    if (stackTagCompound != nullptr)
    {
        itemstack->stackTagCompound = static_cast<NBTTagCompound*>(stackTagCompound->cloneTag());
    }
    stackSize -= i;
    return itemstack;
}

Item* ItemStack::getItem() const
{
    // itemID can originate from the network, so bound it before indexing
    // Item::itemsList. Callers already have to cope with a null Item because
    // most array slots are legitimately empty, and returning null here keeps
    // a bad ID from turning into an out-of-bounds read.
    if (itemID < 0 || itemID >= static_cast<int>(Item::itemsList.size()))
    {
        return nullptr;
    }
    return Item::itemsList[static_cast<std::size_t>(itemID)];
}

int ItemStack::getIconIndex() const
{
    return getItem()->getIconIndex(const_cast<ItemStack*>(this));
}

NBTTagCompound* ItemStack::writeToNBT(NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("id", static_cast<std::int16_t>(itemID));
    nbttagcompound->setByte("Count", static_cast<std::int8_t>(stackSize));
    nbttagcompound->setShort("Damage", static_cast<std::int16_t>(itemDamage));
    if (stackTagCompound != nullptr)
    {
        nbttagcompound->setTag("tag", static_cast<NBTTagCompound*>(stackTagCompound->cloneTag()));
    }
    return nbttagcompound;
}

void ItemStack::readFromNBT(NBTTagCompound* nbttagcompound)
{
    itemID = nbttagcompound->getShort("id");
    stackSize = nbttagcompound->getByte("Count");
    itemDamage = nbttagcompound->getShort("Damage");
    delete stackTagCompound;
    stackTagCompound = nullptr;
    nbt::NBTBase* tag = nbttagcompound->getTag("tag");
    if (tag != nullptr && tag->getType() == 10)
    {
        stackTagCompound = static_cast<NBTTagCompound*>(tag->cloneTag());
    }
}

int ItemStack::getMaxStackSize() const
{
    return getItem()->getItemStackLimit();
}

bool ItemStack::isStackable() const
{
    return getMaxStackSize() > 1 && (!isItemStackDamageable() || !isItemDamaged());
}

bool ItemStack::isItemStackDamageable() const
{
    return Item::itemsList[static_cast<std::size_t>(itemID)]->getMaxDamage() > 0;
}

bool ItemStack::getHasSubtypes() const
{
    return Item::itemsList[static_cast<std::size_t>(itemID)]->getHasSubtypes();
}

bool ItemStack::isItemDamaged() const
{
    return isItemStackDamageable() && itemDamage > 0;
}

int ItemStack::getItemDamageForDisplay() const
{
    return itemDamage;
}

int ItemStack::getItemDamage() const
{
    return itemDamage;
}

void ItemStack::setItemDamage(int i)
{
    itemDamage = i;
}

int ItemStack::getMaxDamage() const
{
    return Item::itemsList[static_cast<std::size_t>(itemID)]->getMaxDamage();
}

ItemStack* ItemStack::copy() const
{
        ItemStack* itemstack = new ItemStack(itemID, stackSize, itemDamage);
        if (stackTagCompound != nullptr)
    {
        itemstack->stackTagCompound = static_cast<NBTTagCompound*>(stackTagCompound->cloneTag());
        if (!itemstack->stackTagCompound->equals(*stackTagCompound))
        {
            return itemstack;
        }
    }
    return itemstack;
}

bool ItemStack::func_46154_a(ItemStack* itemstack, ItemStack* itemstack1)
{
    if (itemstack == nullptr && itemstack1 == nullptr)
    {
        return true;
    }
    if (itemstack == nullptr || itemstack1 == nullptr)
    {
        return false;
    }
    if (itemstack->stackTagCompound == nullptr && itemstack1->stackTagCompound != nullptr)
    {
        return false;
    }
    return itemstack->stackTagCompound == nullptr ||
        (itemstack1->stackTagCompound != nullptr && itemstack->stackTagCompound->equals(*itemstack1->stackTagCompound));
}

bool ItemStack::areItemStacksEqual(ItemStack* itemstack, ItemStack* itemstack1)
{
    if (itemstack == nullptr && itemstack1 == nullptr)
    {
        return true;
    }
    if (itemstack == nullptr || itemstack1 == nullptr)
    {
        return false;
    }
    return itemstack->isItemStackEqual(itemstack1);
}

bool ItemStack::areItemStackTagsEqual(ItemStack* itemstack, ItemStack* itemstack1)
{
    if (itemstack == nullptr && itemstack1 == nullptr)
    {
        return true;
    }

    if (itemstack == nullptr || itemstack1 == nullptr)
    {
        return false;
    }

    if (itemstack->stackTagCompound == nullptr)
    {
        return itemstack1->stackTagCompound == nullptr;
    }

    return itemstack->stackTagCompound->equals(*itemstack1->stackTagCompound);
}

bool ItemStack::isItemStackEqual(ItemStack* itemstack) const
{
    if (stackSize != itemstack->stackSize)
    {
        return false;
    }
    if (itemID != itemstack->itemID)
    {
        return false;
    }
    if (itemDamage != itemstack->itemDamage)
    {
        return false;
    }
    if (stackTagCompound == nullptr && itemstack->stackTagCompound != nullptr)
    {
        return false;
    }
    return stackTagCompound == nullptr ||
        (itemstack->stackTagCompound != nullptr && stackTagCompound->equals(*itemstack->stackTagCompound));
}

bool ItemStack::isItemEqual(ItemStack* itemstack) const
{
    return itemID == itemstack->itemID && itemDamage == itemstack->itemDamage;
}

ItemStack* ItemStack::copyItemStack(ItemStack* itemstack)
{
    return itemstack != nullptr ? itemstack->copy() : nullptr;
}

std::string ItemStack::toString() const
{
    const std::string& s = Item::itemsList[static_cast<std::size_t>(itemID)]->getItemName();
    return std::to_string(stackSize) + "x" + (s.empty() ? std::string("null") : s) + "@" + std::to_string(itemDamage);
}

bool ItemStack::isStackEqual(ItemStack* itemstack) const
{
    return itemID == itemstack->itemID && stackSize == itemstack->stackSize && itemDamage == itemstack->itemDamage;
}

int ItemStack::getMaxItemUseDuration() const
{
    return getItem()->getMaxItemUseDuration(const_cast<ItemStack*>(this));
}

EnumAction ItemStack::getItemUseAction() const
{
    return getItem()->getItemUseAction(const_cast<ItemStack*>(this));
}

bool ItemStack::hasTagCompound() const
{
    return stackTagCompound != nullptr;
}

NBTTagCompound* ItemStack::getTagCompound() const
{
    return stackTagCompound;
}

NBTTagList* ItemStack::getEnchantmentTagList() const
{
    if (stackTagCompound == nullptr)
    {
        return nullptr;
    }
    return static_cast<NBTTagList*>(stackTagCompound->getTag("ench"));
}

void ItemStack::setTagCompound(NBTTagCompound* nbttagcompound)
{
    stackTagCompound = nbttagcompound;
}

bool ItemStack::func_40713_r() const
{
    // Enchantment glint is disabled across the Beta rendering pipeline.
    if (util::EnvironmentMode::isBeta())
    {
        return false;
    }
    return getItem()->hasEffect(const_cast<ItemStack*>(this));
}

bool ItemStack::hasDisplayName() const
{
    // Java ItemStack.hasDisplayName: a display.Name tag exists.
    if (!hasTagCompound())
    {
        return false;
    }
    nbt::NBTTagCompound* tag = getTagCompound();
    return tag->hasKey("display") && tag->getCompoundTag("display")->hasKey("Name");
}

std::string ItemStack::getDisplayName() const
{
    std::string var1 = getItem()->getItemDisplayName(const_cast<ItemStack*>(this));

    if (hasTagCompound())
    {
        nbt::NBTTagCompound* nbttagcompound = getTagCompound();

        if (nbttagcompound->hasKey("display"))
        {
            nbt::NBTTagCompound* nbttagcompound1 = nbttagcompound->getCompoundTag("display");

            if (nbttagcompound1 != nullptr && nbttagcompound1->hasKey("Name"))
            {
                var1 = nbttagcompound1->getString("Name");
            }
        }
    }

    return var1;
}

std::vector<std::string> ItemStack::getItemNameandInformation() const
{
    // Java ItemStack.getTooltip: a custom display.Name renders in italic, reset back afterwards.
    std::string var5 = getItem()->getItemDisplayName(const_cast<ItemStack*>(this));
    if (hasDisplayName())
    {
        var5 = std::string("\247o") + var5 + "\247r";
    }

    std::vector<std::string> arraylist;
    Item* item = getItem();
    arraylist.push_back(var5);
    item->addInformation(const_cast<ItemStack*>(this), arraylist);
    if (hasTagCompound())
    {
        NBTTagList* nbttaglist = getEnchantmentTagList();
        if (nbttaglist != nullptr)
        {
            for (int i = 0; i < nbttaglist->tagCount(); i++)
            {
                int word0 = static_cast<NBTTagCompound*>(nbttaglist->tagAt(i))->getShort("id");
                int word1 = static_cast<NBTTagCompound*>(nbttaglist->tagAt(i))->getShort("lvl");
                if (word0 < 0 || word0 >= static_cast<int>(Enchantment::enchantmentsList.size()))
                {
                    continue;
                }
                if (Enchantment::enchantmentsList[static_cast<std::size_t>(word0)] != nullptr)
                {
                    arraylist.push_back(Enchantment::enchantmentsList[static_cast<std::size_t>(word0)]->getTranslatedName(word1));
                }
            }
        }
    }
    return arraylist;
}

EnumRarity ItemStack::func_40707_s() const
{
    return getItem()->getRarity(const_cast<ItemStack*>(this));
}

bool ItemStack::isItemEnchantable() const
{
    if (!getItem()->isItemTool(const_cast<ItemStack*>(this)))
    {
        return false;
    }
    return !isItemEnchanted();
}

void ItemStack::addEnchantment(Enchantment* enchantment, int i)
{
    if (stackTagCompound == nullptr)
    {
        setTagCompound(new NBTTagCompound());
    }
    if (!stackTagCompound->hasKey("ench"))
    {
        stackTagCompound->setTag("ench", new NBTTagList("ench"));
    }
    NBTTagList* nbttaglist = static_cast<NBTTagList*>(stackTagCompound->getTag("ench"));
    NBTTagCompound* nbttagcompound = new NBTTagCompound();
    nbttagcompound->setShort("id", static_cast<std::int16_t>(enchantment->effectId));
    nbttagcompound->setShort("lvl", static_cast<std::int8_t>(i));
    nbttaglist->setTag(nbttagcompound);
}

bool ItemStack::isItemEnchanted() const
{
    return stackTagCompound != nullptr && stackTagCompound->hasKey("ench");
}

EntityItemFrame* ItemStack::getItemFrame() const
{
    return itemFrame;
}

void ItemStack::setItemFrame(EntityItemFrame* frame)
{
    itemFrame = frame;
}

bool ItemStack::isOnItemFrame() const
{
    return itemFrame != nullptr;
}

bool ItemStack::useItem(EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    bool flag = getItem()->onItemUse(this, entityplayer, world, i, j, k, l);
    if (flag)
    {
        entityplayer->addStat(StatList::objectUseStats[static_cast<std::size_t>(itemID)], 1);
    }
    return flag;
}

float ItemStack::getStrVsBlock(Block* block)
{
    return getItem()->getStrVsBlock(this, block);
}

ItemStack* ItemStack::useItemRightClick(World* world, EntityPlayer* entityplayer)
{
    return getItem()->onItemRightClick(this, world, entityplayer);
}

ItemStack* ItemStack::onFoodEaten(World* world, EntityPlayer* entityplayer)
{
    return getItem()->onFoodEaten(this, world, entityplayer);
}

void ItemStack::damageItem(int i, EntityLiving* entityliving)
{
    // TU11: creative players never deplete durability.
    EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(entityliving);
    if (entityplayer != nullptr && entityplayer->capabilities->depleteBuckets)
    {
        return;
    }
    if (!isItemStackDamageable())
    {
        return;
    }
    if (i > 0 && dynamic_cast<EntityPlayer*>(entityliving) != nullptr)
    {
        int j = EnchantmentHelper::getUnbreakingModifier(static_cast<EntityPlayer*>(entityliving)->inventory);
        if (j > 0 && entityliving->worldObj->rand->nextInt(j + 1) > 0)
        {
            return;
        }
    }
    itemDamage += i;
    if (itemDamage > getMaxDamage())
    {
        entityliving->func_41005_b(this);
        if (dynamic_cast<EntityPlayer*>(entityliving) != nullptr)
        {
            static_cast<EntityPlayer*>(entityliving)->addStat(StatList::objectBreakStats[static_cast<std::size_t>(itemID)], 1);
        }
        stackSize--;
        if (stackSize < 0)
        {
            stackSize = 0;
        }
        itemDamage = 0;
    }
}

void ItemStack::hitEntity(EntityLiving* entityliving, EntityPlayer* entityplayer)
{
    bool flag = getItem()->hitEntity(this, entityliving, entityplayer);
    if (flag)
    {
        entityplayer->addStat(StatList::objectUseStats[static_cast<std::size_t>(itemID)], 1);
    }
}

void ItemStack::onDestroyBlock(int i, int j, int k, int l, EntityPlayer* entityplayer)
{
    bool flag = getItem()->onBlockDestroyed(this, i, j, k, l, entityplayer);
    if (flag)
    {
        entityplayer->addStat(StatList::objectUseStats[static_cast<std::size_t>(itemID)], 1);
    }
}

int ItemStack::getDamageVsEntity(Entity* entity)
{
    return getItem()->getDamageVsEntity(entity);
}

bool ItemStack::canHarvestBlock(Block* block)
{
    return getItem()->canHarvestBlock(block);
}

void ItemStack::onItemDestroyedByUse(EntityPlayer*)
{
}

void ItemStack::useItemOnEntity(EntityLiving* entityliving)
{
    getItem()->useItemOnEntity(this, entityliving);
}

void ItemStack::updateAnimation(World* world, Entity* entity, int i, bool flag)
{
    if (animationsToGo > 0)
    {
        animationsToGo--;
    }
    getItem()->onUpdate(this, world, entity, i, flag);
}

void ItemStack::onCrafting(World* world, EntityPlayer* entityplayer)
{
    entityplayer->addStat(StatList::objectCraftStats[static_cast<std::size_t>(itemID)], stackSize);
    getItem()->onCreated(this, world, entityplayer);
}

void ItemStack::onCrafting(World* world, EntityPlayer* entityplayer, int i)
{
    entityplayer->addStat(StatList::objectCraftStats[static_cast<std::size_t>(itemID)], i);
    getItem()->onCreated(this, world, entityplayer);
}

void ItemStack::onPlayerStoppedUsing(World* world, EntityPlayer* entityplayer, int i)
{
    getItem()->onPlayerStoppedUsing(this, world, entityplayer, i);
}

} // namespace RevisionEngine
