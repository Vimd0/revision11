#pragma once

#include "world/item/EnumAction.h"
#include "world/item/EnumRarity.h"
#include "util/Random.h"

#include <array>
#include <string>
#include <vector>

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

class Block;
class Entity;
class EntityLiving;
class EntityPlayer;
class ItemStack;
class ItemMap;
class ItemShears;
class ItemPotion;
class World;

// Item name/potionModifier use an empty string to represent Java's null
// (getItemName() == "" means the Java field was null).
class Item
{
public:
    static RevisionEngine::util::Random itemRand;
    static std::array<Item*, 32000> itemsList;

    static void initializeItems();

    static Item* shovelSteel;
    static Item* pickaxeSteel;
    static Item* axeSteel;
    static Item* flintAndSteel;
    static Item* appleRed;
    static Item* bow;
    static Item* arrow;
    static Item* coal;
    static Item* diamond;
    static Item* ingotIron;
    static Item* ingotGold;
    static Item* swordSteel;
    static Item* swordWood;
    static Item* shovelWood;
    static Item* pickaxeWood;
    static Item* axeWood;
    static Item* swordStone;
    static Item* shovelStone;
    static Item* pickaxeStone;
    static Item* axeStone;
    static Item* swordDiamond;
    static Item* shovelDiamond;
    static Item* pickaxeDiamond;
    static Item* axeDiamond;
    static Item* stick;
    static Item* bowlEmpty;
    static Item* bowlSoup;
    static Item* swordGold;
    static Item* shovelGold;
    static Item* pickaxeGold;
    static Item* axeGold;
    static Item* silk;
    static Item* feather;
    static Item* gunpowder;
    static Item* hoeWood;
    static Item* hoeStone;
    static Item* hoeSteel;
    static Item* hoeDiamond;
    static Item* hoeGold;
    static Item* seeds;
    static Item* wheat;
    static Item* bread;
    static Item* helmetLeather;
    static Item* plateLeather;
    static Item* legsLeather;
    static Item* bootsLeather;
    static Item* helmetChain;
    static Item* plateChain;
    static Item* legsChain;
    static Item* bootsChain;
    static Item* helmetSteel;
    static Item* plateSteel;
    static Item* legsSteel;
    static Item* bootsSteel;
    static Item* helmetDiamond;
    static Item* plateDiamond;
    static Item* legsDiamond;
    static Item* bootsDiamond;
    static Item* helmetGold;
    static Item* plateGold;
    static Item* legsGold;
    static Item* bootsGold;
    static Item* flint;
    static Item* porkRaw;
    static Item* porkCooked;
    static Item* painting;
    static Item* appleGold;
    static Item* sign;
    static Item* doorWood;
    static Item* bucketEmpty;
    static Item* bucketWater;
    static Item* bucketLava;
    static Item* minecartEmpty;
    static Item* saddle;
    static Item* doorSteel;
    static Item* redstone;
    static Item* snowball;
    static Item* boat;
    static Item* leather;
    static Item* bucketMilk;
    static Item* brick;
    static Item* clay;
    static Item* reed;
    static Item* paper;
    static Item* book;
    static Item* slimeBall;
    static Item* minecartCrate;
    static Item* minecartPowered;
    static Item* egg;
    static Item* compass;
    static Item* fishingRod;
    static Item* pocketSundial;
    static Item* lightStoneDust;
    static Item* fishRaw;
    static Item* fishCooked;
    static Item* dyePowder;
    static Item* bone;
    static Item* sugar;
    static Item* cake;
    static Item* bed;
    static Item* redstoneRepeater;
    static Item* cookie;
    static ItemMap* map;
    static ItemShears* shears;
    static Item* melon;
    static Item* pumpkinSeeds;
    static Item* melonSeeds;
    static Item* beefRaw;
    static Item* beefCooked;
    static Item* chickenRaw;
    static Item* chickenCooked;
    static Item* rottenFlesh;
    static Item* enderPearl;
    static Item* blazeRod;
    static Item* ghastTear;
    static Item* goldNugget;
    static Item* netherStalkSeeds;
    static ItemPotion* potion;
    static Item* glassBottle;
    static Item* spiderEye;
    static Item* fermentedSpiderEye;
    static Item* blazePowder;
    static Item* magmaCream;
    static Item* brewingStand;
    static Item* cauldron;
    static Item* eyeOfEnder;
    static Item* speckledMelon;
    static Item* field_44019_bC;
    static Item* expBottle;
    static Item* fireballCharge;
    static Item* itemFrame;
    static Item* camera;
    static Item* quiver;
    static Item* netherrackBrick;
    static Item* record13;
    static Item* recordCat;
    static Item* recordBlocks;
    static Item* recordChirp;
    static Item* recordFar;
    static Item* recordMall;
    static Item* recordMellohi;
    static Item* recordStal;
    static Item* recordStrad;
    static Item* recordWard;
    static Item* record11;
    static Item* recordTamed;

    virtual ~Item() = default;

    virtual int getIconFromDamage(int i);
    int getIconIndex(ItemStack* itemstack);
    virtual float getStrVsBlock(ItemStack* itemstack, Block* block);
    virtual int getItemStackLimit();
    virtual int getMetadata(int i);
    virtual bool getHasSubtypes();
    virtual int getMaxDamage();
    virtual bool isDamageable();
    virtual bool getCustomDamageBar(ItemStack* itemstack, int& width, int& colour);
    virtual bool canHarvestBlock(Block* block);
    virtual bool isFull3D();
    virtual bool isLiquidClipItem() const { return false; }
    virtual bool shouldRotateAroundWhenRendering();
    virtual std::string getLocalItemName(ItemStack* itemstack);
    virtual std::string getItemName();
    virtual std::string getItemNameIS(ItemStack* itemstack);
    virtual bool func_46059_i(ItemStack* itemstack);
    virtual bool func_46056_k();
    virtual Item* getContainerItem();
    virtual bool hasContainerItem();
    virtual std::string getStatName();
    virtual int getColorFromDamage(int i, int j);
    virtual EnumAction getItemUseAction(ItemStack* itemstack);
    virtual int getMaxItemUseDuration(ItemStack* itemstack);
    virtual std::string getPotionModifier();
    virtual bool isValidBrewingIngredient();
    virtual void addInformation(ItemStack* itemstack, std::vector<std::string>& list);
    virtual std::string getItemDisplayName(ItemStack* itemstack);
    virtual bool hasEffect(ItemStack* itemstack);
    virtual EnumRarity getRarity(ItemStack* itemstack);
    virtual bool isItemTool(ItemStack* itemstack);
    virtual int getItemEnchantability();
    virtual bool func_46058_c();
    virtual int func_46057_a(int i, int j);
    virtual bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l);
    virtual ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer);
    virtual ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer);
    virtual bool hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving* entityliving1);
    virtual bool onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving);
    virtual int getDamageVsEntity(Entity* entity);
    virtual void useItemOnEntity(ItemStack* itemstack, EntityLiving* entityliving);
    virtual void onUpdate(ItemStack* itemstack, World* world, Entity* entity, int i, bool flag);
    virtual void onCreated(ItemStack* itemstack, World* world, EntityPlayer* entityplayer);
    virtual void onPlayerStoppedUsing(ItemStack* itemstack, World* world, EntityPlayer* entityplayer, int i);

    Item* setIconIndex(int i);
    Item* setMaxStackSize(int i);
    Item* setIconCoord(int i, int j);
    Item* setFull3D();
    virtual Item* setItemName(const std::string& s);
    Item* setContainerItem(Item* item);

    const int shiftedIndex;

protected:
    explicit Item(int i);

    Item* setHasSubtypes(bool flag);
    Item* setMaxDamage(int i);
    Item* setPotionModifier(const std::string& s);
    RevisionEngine::util::MovingObjectPosition* func_40402_a(World* world, EntityPlayer* entityplayer, bool flag);

    int maxStackSize;
    int iconIndex;
    bool bFull3D;
    bool hasSubtypes;

private:
    int maxDamage;
    Item* containerItem;
    std::string potionModifier;
    std::string itemName;
};

} // namespace RevisionEngine
