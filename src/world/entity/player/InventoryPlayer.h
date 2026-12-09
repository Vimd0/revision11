#pragma once

#include "world/inventory/IInventory.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagList;
}

namespace RevisionEngine
{

class Block;
class Entity;
class EntityPlayer;
class ItemStack;

// Player inventory: hotbar, main slots and armor.
class InventoryPlayer : public IInventory
{
public:
    ItemStack* mainInventory[36];
    ItemStack* armorInventory[4];
    int currentItem;
    EntityPlayer* player;
    bool inventoryChanged;

    explicit InventoryPlayer(EntityPlayer* entityplayer);

    ItemStack* getCurrentItem();
    void setCurrentItem(int i, int j, bool flag, bool flag1);
    void changeCurrentItem(int i);
    void decrementAnimations();
    bool consumeInventoryItem(int i);
    bool hasItem(int i);
    bool addItemStackToInventory(ItemStack* itemstack);
    void dropAllItems();
    ItemStack* decrStackSize(int i, int j) override;
    void setInventorySlotContents(int i, ItemStack* itemstack) override;
    float getStrVsBlock(Block* block);
    nbt::NBTTagList* writeToNBT(nbt::NBTTagList* nbttaglist);
    void readFromNBT(nbt::NBTTagList* nbttaglist);
    int getSizeInventory() override;
    ItemStack* getStackInSlot(int i) override;
    std::string getInvName() override;
    int getInventoryStackLimit() override;
    int getDamageVsEntity(Entity* entity);
    bool canHarvestBlock(Block* block);
    ItemStack* armorItemInSlot(int i);
    int getTotalArmorValue();
    void damageArmor(int i);
    void onInventoryChanged() override;
    ItemStack* getItemStack();
    void setItemStack(ItemStack* itemstack);
    bool isUseableByPlayer(EntityPlayer* entityplayer) override;
    bool hasItemStack(ItemStack* itemstack);
    void openChest() override;
    void closeChest() override;
    void copyInventory(InventoryPlayer* inventoryplayer);

private:
    int getInventorySlotContainItem(int i);
    int getInventorySlotContainItemAndDamage(int i, int j);
    int storeItemStack(ItemStack* itemstack);
    int getFirstEmptyStack();
    int storePartialItemStack(ItemStack* itemstack);

    ItemStack* itemStack;
};

} // namespace RevisionEngine

