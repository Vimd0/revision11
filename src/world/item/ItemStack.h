#pragma once

#include "world/item/EnumAction.h"
#include "world/item/EnumRarity.h"

#include <string>
#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
class NBTTagList;
}

namespace RevisionEngine
{

class Block;
class Enchantment;
class Entity;
class EntityItemFrame;
class EntityLiving;
class EntityPlayer;
class Item;
class World;

// Item stack with item type, count and damage value.
class ItemStack
{
public:
    int stackSize;
    int animationsToGo;
    int itemID;
    nbt::NBTTagCompound* stackTagCompound;

    explicit ItemStack(Block* block);
    ItemStack(Block* block, int i);
    ItemStack(Block* block, int i, int j);
    explicit ItemStack(Item* item);
    ItemStack(Item* item, int i);
    ItemStack(Item* item, int i, int j);
    ItemStack(int i, int j, int k);
    ~ItemStack();

    static ItemStack* loadItemStackFromNBT(nbt::NBTTagCompound* nbttagcompound);

    ItemStack* splitStack(int i);
    Item* getItem() const;
    int getIconIndex() const;

    nbt::NBTTagCompound* writeToNBT(nbt::NBTTagCompound* nbttagcompound);
    void readFromNBT(nbt::NBTTagCompound* nbttagcompound);

    int getMaxStackSize() const;
    bool isStackable() const;
    bool isItemStackDamageable() const;
    bool getHasSubtypes() const;
    bool isItemDamaged() const;
    int getItemDamageForDisplay() const;
    int getItemDamage() const;
    void setItemDamage(int i);
    int getMaxDamage() const;

    ItemStack* copy() const;

    static bool func_46154_a(ItemStack* itemstack, ItemStack* itemstack1);
    static bool areItemStacksEqual(ItemStack* itemstack, ItemStack* itemstack1);
    static bool areItemStackTagsEqual(ItemStack* itemstack, ItemStack* itemstack1);

    bool isItemEqual(ItemStack* itemstack) const;
    static ItemStack* copyItemStack(ItemStack* itemstack);
    std::string toString() const;
    bool isStackEqual(ItemStack* itemstack) const;

    int getMaxItemUseDuration() const;
    EnumAction getItemUseAction() const;

    bool useItem(EntityPlayer* entityplayer, World* world, int i, int j, int k, int l);
    float getStrVsBlock(Block* block);
    ItemStack* useItemRightClick(World* world, EntityPlayer* entityplayer);
    ItemStack* onFoodEaten(World* world, EntityPlayer* entityplayer);
    void damageItem(int i, EntityLiving* entityliving);
    void hitEntity(EntityLiving* entityliving, EntityPlayer* entityplayer);
    void onDestroyBlock(int i, int j, int k, int l, EntityPlayer* entityplayer);
    int getDamageVsEntity(Entity* entity);
    bool canHarvestBlock(Block* block);
    void onItemDestroyedByUse(EntityPlayer* entityplayer);
    void useItemOnEntity(EntityLiving* entityliving);
    void updateAnimation(World* world, Entity* entity, int i, bool flag);
    void onCrafting(World* world, EntityPlayer* entityplayer);
    void onCrafting(World* world, EntityPlayer* entityplayer, int i);
    void onPlayerStoppedUsing(World* world, EntityPlayer* entityplayer, int i);

    bool hasTagCompound() const;
    nbt::NBTTagCompound* getTagCompound() const;
    nbt::NBTTagList* getEnchantmentTagList() const;
    void setTagCompound(nbt::NBTTagCompound* nbttagcompound);

    bool func_40713_r() const;
    bool hasDisplayName() const;
    std::string getDisplayName() const;
    std::vector<std::string> getItemNameandInformation() const;
    EnumRarity func_40707_s() const;
    bool isItemEnchantable() const;
    void addEnchantment(Enchantment* enchantment, int i);
    bool isItemEnchanted() const;

    EntityItemFrame* getItemFrame() const;
    void setItemFrame(EntityItemFrame* frame);
    bool isOnItemFrame() const;

private:
    ItemStack();
    bool isItemStackEqual(ItemStack* itemstack) const;

    int itemDamage;
    EntityItemFrame* itemFrame;
};

} // namespace RevisionEngine
