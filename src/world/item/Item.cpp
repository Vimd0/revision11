#include "world/item/Item.h"

#include "world/item/ItemCamera.h"
#include "world/item/ItemQuiver.h"

#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "world/item/EnumArmorMaterial.h"
#include "world/item/EnumToolMaterial.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemAppleGold.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemAxe.h"
#include "world/item/ItemBed.h"
#include "world/item/ItemBoat.h"
#include "world/item/ItemBow.h"
#include "world/item/ItemBucket.h"
#include "world/item/ItemBucketMilk.h"
#include "world/item/ItemCoal.h"
#include "world/item/ItemDoor.h"
#include "world/item/ItemDye.h"
#include "world/item/ItemEgg.h"
#include "world/item/ItemEnderEye.h"
#include "world/item/ItemEnderPearl.h"
#include "world/item/ItemExpBottle.h"
#include "world/item/ItemFireball.h"
#include "world/item/ItemFishingRod.h"
#include "world/item/ItemHangingEntity.h"
#include "world/item/ItemFlintAndSteel.h"
#include "world/item/ItemFood.h"
#include "world/item/ItemGlassBottle.h"
#include "world/item/ItemHoe.h"
#include "world/item/ItemMap.h"
#include "world/item/ItemMinecart.h"
#include "world/item/ItemMonsterPlacer.h"
#include "world/item/ItemPainting.h"
#include "world/item/ItemPickaxe.h"
#include "world/item/ItemPotion.h"
#include "stats/StatList.h"
#include "world/item/ItemRecord.h"
#include "world/item/ItemRedstone.h"
#include "world/item/ItemReed.h"
#include "world/item/ItemSaddle.h"
#include "world/item/ItemSeeds.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemSign.h"
#include "world/item/ItemSnowball.h"
#include "world/item/ItemSoup.h"
#include "world/item/ItemSpade.h"
#include "world/item/ItemSword.h"
#include "world/level/material/Material.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionHelper.h"
#include "world/item/ItemStack.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

#include <cstdio>
#include <string>

namespace RevisionEngine
{

RevisionEngine::util::Random Item::itemRand{};
std::array<Item*, 32000> Item::itemsList{};

Item* Item::shovelSteel = nullptr;
Item* Item::pickaxeSteel = nullptr;
Item* Item::axeSteel = nullptr;
Item* Item::flintAndSteel = nullptr;
Item* Item::appleRed = nullptr;
Item* Item::bow = nullptr;
Item* Item::arrow = nullptr;
Item* Item::coal = nullptr;
Item* Item::diamond = nullptr;
Item* Item::ingotIron = nullptr;
Item* Item::ingotGold = nullptr;
Item* Item::swordSteel = nullptr;
Item* Item::swordWood = nullptr;
Item* Item::shovelWood = nullptr;
Item* Item::pickaxeWood = nullptr;
Item* Item::axeWood = nullptr;
Item* Item::swordStone = nullptr;
Item* Item::shovelStone = nullptr;
Item* Item::pickaxeStone = nullptr;
Item* Item::axeStone = nullptr;
Item* Item::swordDiamond = nullptr;
Item* Item::shovelDiamond = nullptr;
Item* Item::pickaxeDiamond = nullptr;
Item* Item::axeDiamond = nullptr;
Item* Item::stick = nullptr;
Item* Item::bowlEmpty = nullptr;
Item* Item::bowlSoup = nullptr;
Item* Item::swordGold = nullptr;
Item* Item::shovelGold = nullptr;
Item* Item::pickaxeGold = nullptr;
Item* Item::axeGold = nullptr;
Item* Item::silk = nullptr;
Item* Item::feather = nullptr;
Item* Item::gunpowder = nullptr;
Item* Item::hoeWood = nullptr;
Item* Item::hoeStone = nullptr;
Item* Item::hoeSteel = nullptr;
Item* Item::hoeDiamond = nullptr;
Item* Item::hoeGold = nullptr;
Item* Item::seeds = nullptr;
Item* Item::wheat = nullptr;
Item* Item::bread = nullptr;
Item* Item::helmetLeather = nullptr;
Item* Item::plateLeather = nullptr;
Item* Item::legsLeather = nullptr;
Item* Item::bootsLeather = nullptr;
Item* Item::helmetChain = nullptr;
Item* Item::plateChain = nullptr;
Item* Item::legsChain = nullptr;
Item* Item::bootsChain = nullptr;
Item* Item::helmetSteel = nullptr;
Item* Item::plateSteel = nullptr;
Item* Item::legsSteel = nullptr;
Item* Item::bootsSteel = nullptr;
Item* Item::helmetDiamond = nullptr;
Item* Item::plateDiamond = nullptr;
Item* Item::legsDiamond = nullptr;
Item* Item::bootsDiamond = nullptr;
Item* Item::helmetGold = nullptr;
Item* Item::plateGold = nullptr;
Item* Item::legsGold = nullptr;
Item* Item::bootsGold = nullptr;
Item* Item::flint = nullptr;
Item* Item::porkRaw = nullptr;
Item* Item::porkCooked = nullptr;
Item* Item::painting = nullptr;
Item* Item::appleGold = nullptr;
Item* Item::sign = nullptr;
Item* Item::doorWood = nullptr;
Item* Item::bucketEmpty = nullptr;
Item* Item::bucketWater = nullptr;
Item* Item::bucketLava = nullptr;
Item* Item::minecartEmpty = nullptr;
Item* Item::saddle = nullptr;
Item* Item::doorSteel = nullptr;
Item* Item::redstone = nullptr;
Item* Item::snowball = nullptr;
Item* Item::boat = nullptr;
Item* Item::leather = nullptr;
Item* Item::bucketMilk = nullptr;
Item* Item::brick = nullptr;
Item* Item::clay = nullptr;
Item* Item::reed = nullptr;
Item* Item::paper = nullptr;
Item* Item::book = nullptr;
Item* Item::slimeBall = nullptr;
Item* Item::minecartCrate = nullptr;
Item* Item::minecartPowered = nullptr;
Item* Item::egg = nullptr;
Item* Item::compass = nullptr;
Item* Item::fishingRod = nullptr;
Item* Item::pocketSundial = nullptr;
Item* Item::lightStoneDust = nullptr;
Item* Item::fishRaw = nullptr;
Item* Item::fishCooked = nullptr;
Item* Item::dyePowder = nullptr;
Item* Item::bone = nullptr;
Item* Item::sugar = nullptr;
Item* Item::cake = nullptr;
Item* Item::bed = nullptr;
Item* Item::redstoneRepeater = nullptr;
Item* Item::cookie = nullptr;
ItemMap* Item::map = nullptr;
ItemShears* Item::shears = nullptr;
Item* Item::melon = nullptr;
Item* Item::pumpkinSeeds = nullptr;
Item* Item::melonSeeds = nullptr;
Item* Item::beefRaw = nullptr;
Item* Item::beefCooked = nullptr;
Item* Item::chickenRaw = nullptr;
Item* Item::chickenCooked = nullptr;
Item* Item::rottenFlesh = nullptr;
Item* Item::enderPearl = nullptr;
Item* Item::blazeRod = nullptr;
Item* Item::ghastTear = nullptr;
Item* Item::goldNugget = nullptr;
Item* Item::netherStalkSeeds = nullptr;
ItemPotion* Item::potion = nullptr;
Item* Item::glassBottle = nullptr;
Item* Item::spiderEye = nullptr;
Item* Item::fermentedSpiderEye = nullptr;
Item* Item::blazePowder = nullptr;
Item* Item::magmaCream = nullptr;
Item* Item::brewingStand = nullptr;
Item* Item::cauldron = nullptr;
Item* Item::eyeOfEnder = nullptr;
Item* Item::speckledMelon = nullptr;
Item* Item::field_44019_bC = nullptr;
Item* Item::expBottle = nullptr;
Item* Item::fireballCharge = nullptr;
Item* Item::itemFrame = nullptr;
Item* Item::netherrackBrick = nullptr;
Item* Item::record13 = nullptr;
Item* Item::recordCat = nullptr;
Item* Item::recordBlocks = nullptr;
Item* Item::recordChirp = nullptr;
Item* Item::recordFar = nullptr;
Item* Item::recordMall = nullptr;
Item* Item::recordMellohi = nullptr;
Item* Item::recordStal = nullptr;
Item* Item::recordStrad = nullptr;
Item* Item::recordWard = nullptr;
Item* Item::record11 = nullptr;
Item* Item::recordTamed = nullptr;
Item* Item::camera = nullptr;
Item* Item::quiver = nullptr;

Item::Item(int i) : shiftedIndex(256 + i), maxStackSize(64), iconIndex(0), bFull3D(false), hasSubtypes(false), maxDamage(0), containerItem(nullptr), potionModifier(), itemName()
{
    if (itemsList[static_cast<std::size_t>(256 + i)] != nullptr)
    {
        std::printf("CONFLICT @ %d\n", i);
    }
    itemsList[static_cast<std::size_t>(256 + i)] = this;
}

Item* Item::setIconIndex(int i)
{
    iconIndex = i;
    return this;
}

Item* Item::setMaxStackSize(int i)
{
    maxStackSize = i;
    return this;
}

Item* Item::setIconCoord(int i, int j)
{
    iconIndex = i + j * 16;
    return this;
}

int Item::getIconFromDamage(int)
{
    return iconIndex;
}

int Item::getIconIndex(ItemStack* itemstack)
{
    return getIconFromDamage(itemstack->getItemDamage());
}

float Item::getStrVsBlock(ItemStack*, Block*)
{
    return 1.0f;
}

int Item::getItemStackLimit()
{
    return maxStackSize;
}

int Item::getMetadata(int)
{
    return 0;
}

bool Item::getHasSubtypes()
{
    return hasSubtypes;
}

Item* Item::setHasSubtypes(bool flag)
{
    hasSubtypes = flag;
    return this;
}

int Item::getMaxDamage()
{
    return maxDamage;
}

Item* Item::setMaxDamage(int i)
{
    maxDamage = i;
    return this;
}

bool Item::isDamageable()
{
    return maxDamage > 0 && !hasSubtypes;
}

bool Item::getCustomDamageBar(ItemStack* itemstack, int& width, int& colour)
{
    (void)itemstack;
    (void)width;
    (void)colour;
    return false;
}

bool Item::canHarvestBlock(Block*)
{
    return false;
}

Item* Item::setFull3D()
{
    bFull3D = true;
    return this;
}

bool Item::isFull3D()
{
    // b1.7.3 and Pocket marks sugar as full 3D.
    if (this == sugar)
    {
        const client::Minecraft* mc = client::Minecraft::theMinecraft;
        const World* world = mc != nullptr ? mc->theWorld : nullptr;
        if (world != nullptr && (world->isBetaWorldFeature() || world->isPocketWorldFeature()))
        {
            return true;
        }
    }
    return bFull3D;
}

bool Item::shouldRotateAroundWhenRendering()
{
    return false;
}

Item* Item::setItemName(const std::string& s)
{
    itemName = "item." + s;
    return this;
}

std::string Item::getLocalItemName(ItemStack* itemstack)
{
    const std::string& s = getItemNameIS(itemstack);
    if (s.empty())
    {
        return "";
    }
    return StatCollector::translateToLocal(s);
}

std::string Item::getItemName()
{
    return itemName;
}

std::string Item::getItemNameIS(ItemStack*)
{
    return itemName;
}

Item* Item::setContainerItem(Item* item)
{
    containerItem = item;
    return this;
}

bool Item::func_46059_i(ItemStack*)
{
    return true;
}

bool Item::func_46056_k()
{
    return false;
}

Item* Item::getContainerItem()
{
    return containerItem;
}

bool Item::hasContainerItem()
{
    return containerItem != nullptr;
}

std::string Item::getStatName()
{
    const std::string& s = getItemName();
    return StatCollector::translateToLocal((s.empty() ? std::string("null") : s) + ".name");
}

int Item::getColorFromDamage(int, int)
{
    return 0xffffff;
}

EnumAction Item::getItemUseAction(ItemStack*)
{
    return EnumAction::none;
}

int Item::getMaxItemUseDuration(ItemStack*)
{
    return 0;
}

Item* Item::setPotionModifier(const std::string& s)
{
    potionModifier = s;
    return this;
}

std::string Item::getPotionModifier()
{
    return potionModifier;
}

bool Item::isValidBrewingIngredient()
{
    return !potionModifier.empty();
}

void Item::addInformation(ItemStack*, std::vector<std::string>&)
{
}

std::string Item::getItemDisplayName(ItemStack* itemstack)
{
    const std::string localName = getLocalItemName(itemstack);
    std::string s = StringTranslate::getInstance()->translateNamedKey(localName);
    if (s.empty())
    {
        // Shows the raw name if no translation is available.
        s = localName.empty() ? getItemName() : localName;
    }
    std::size_t begin = 0;
    while (begin < s.size() && static_cast<unsigned char>(s[begin]) <= 0x20u)
    {
        begin++;
    }
    std::size_t end = s.size();
    while (end > begin && static_cast<unsigned char>(s[end - 1]) <= 0x20u)
    {
        end--;
    }
    return s.substr(begin, end - begin);
}

bool Item::hasEffect(ItemStack* itemstack)
{
    return itemstack->isItemEnchanted();
}

EnumRarity Item::getRarity(ItemStack* itemstack)
{
    if (itemstack->isItemEnchanted())
    {
        return EnumRarity::rare;
    }
    return EnumRarity::common;
}

bool Item::isItemTool(ItemStack*)
{
    return getItemStackLimit() == 1 && isDamageable();
}

int Item::getItemEnchantability()
{
    return 0;
}

bool Item::func_46058_c()
{
    return false;
}

int Item::func_46057_a(int i, int)
{
    return getIconFromDamage(i);
}

bool Item::onItemUse(ItemStack*, EntityPlayer*, World*, int, int, int, int)
{
    return false;
}

ItemStack* Item::onItemRightClick(ItemStack* itemstack, World*, EntityPlayer*)
{
    return itemstack;
}

ItemStack* Item::onFoodEaten(ItemStack* itemstack, World*, EntityPlayer*)
{
    return itemstack;
}

bool Item::hitEntity(ItemStack*, EntityLiving*, EntityLiving*)
{
    return false;
}

bool Item::onBlockDestroyed(ItemStack*, int, int, int, int, EntityLiving*)
{
    return false;
}

int Item::getDamageVsEntity(Entity*)
{
    return 1;
}

void Item::useItemOnEntity(ItemStack*, EntityLiving*)
{
}

void Item::onUpdate(ItemStack*, World*, Entity*, int, bool)
{
}

void Item::onCreated(ItemStack*, World*, EntityPlayer*)
{
}

void Item::onPlayerStoppedUsing(ItemStack*, World*, EntityPlayer*, int)
{
}

RevisionEngine::util::MovingObjectPosition* Item::func_40402_a(World* world, EntityPlayer* entityplayer, bool flag)
{
    float f = 1.0f;
    float f1 = entityplayer->prevRotationPitch + (entityplayer->rotationPitch - entityplayer->prevRotationPitch) * f;
    float f2 = entityplayer->prevRotationYaw + (entityplayer->rotationYaw - entityplayer->prevRotationYaw) * f;
    double d = entityplayer->prevPosX + (entityplayer->posX - entityplayer->prevPosX) * static_cast<double>(f);
    double d1 = (entityplayer->prevPosY + (entityplayer->posY - entityplayer->prevPosY) * static_cast<double>(f) + 1.6200000000000001) - static_cast<double>(entityplayer->yOffset);
    double d2 = entityplayer->prevPosZ + (entityplayer->posZ - entityplayer->prevPosZ) * static_cast<double>(f);
    RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(d, d1, d2);
    float f3 = RevisionEngine::util::MathHelper::cos(-f2 * 0.01745329f - 3.141593f);
    float f4 = RevisionEngine::util::MathHelper::sin(-f2 * 0.01745329f - 3.141593f);
    float f5 = -RevisionEngine::util::MathHelper::cos(-f1 * 0.01745329f);
    float f6 = RevisionEngine::util::MathHelper::sin(-f1 * 0.01745329f);
    float f7 = f4 * f5;
    float f8 = f6;
    float f9 = f3 * f5;
    double d3 = 5.0;
    RevisionEngine::util::Vec3D* vec3d1 = vec3d->addVector(static_cast<double>(f7) * d3, static_cast<double>(f8) * d3, static_cast<double>(f9) * d3);
    return world->rayTraceBlocks_do_do(vec3d, vec3d1, flag, !flag);
}

void Item::initializeItems()
{
    static bool initialized = false;
    if (initialized)
    {
        return;
    }
    initialized = true;

    // Items
    flintAndSteel = (new ItemFlintAndSteel(3))->setIconCoord(5, 0)->setItemName("flintAndSteel");
    appleRed = (new ItemFood(4, 4, 0.3f, false))->setIconCoord(10, 0)->setItemName("apple");
    bow = (new ItemBow(5))->setIconCoord(5, 1)->setItemName("bow");
    arrow = (new Item(6))->setIconCoord(5, 2)->setItemName("arrow");
    coal = (new ItemCoal(7))->setIconCoord(7, 0)->setItemName("coal");
    diamond = (new Item(8))->setIconCoord(7, 3)->setItemName("emerald");
    ingotIron = (new Item(9))->setIconCoord(7, 1)->setItemName("ingotIron");
    ingotGold = (new Item(10))->setIconCoord(7, 2)->setItemName("ingotGold");
    stick = (new Item(24))->setIconCoord(5, 3)->setFull3D()->setItemName("stick");
    bowlEmpty = (new Item(25))->setIconCoord(7, 4)->setItemName("bowl");
    bowlSoup = (new ItemSoup(26, 8))->setIconCoord(8, 4)->setItemName("mushroomStew");
    silk = (new Item(31))->setIconCoord(8, 0)->setItemName("string");
    feather = (new Item(32))->setIconCoord(8, 1)->setItemName("feather");
    wheat = (new Item(40))->setIconCoord(9, 1)->setItemName("wheat");
    bread = (new ItemFood(41, 5, 0.6f, false))->setIconCoord(9, 2)->setItemName("bread");
    flint = (new Item(62))->setIconCoord(6, 0)->setItemName("flint");
    porkRaw = (new ItemFood(63, 3, 0.3f, true))->setIconCoord(7, 5)->setItemName("porkchopRaw");
    porkCooked = (new ItemFood(64, 8, 0.8f, true))->setIconCoord(8, 5)->setItemName("porkchopCooked");
    painting = (new ItemPainting(65))->setIconCoord(10, 1)->setItemName("painting");
    sign = (new ItemSign(67))->setIconCoord(10, 2)->setItemName("sign");
    minecartEmpty = (new ItemMinecart(72, 0))->setIconCoord(7, 8)->setItemName("minecart");
    saddle = (new ItemSaddle(73))->setIconCoord(8, 6)->setItemName("saddle");
    snowball = (new ItemSnowball(76))->setIconCoord(14, 0)->setItemName("snowball");
    boat = (new ItemBoat(77))->setIconCoord(8, 8)->setItemName("boat");
    leather = (new Item(78))->setIconCoord(7, 6)->setItemName("leather");
    brick = (new Item(80))->setIconCoord(6, 1)->setItemName("brick");
    clay = (new Item(81))->setIconCoord(9, 3)->setItemName("clay");
    paper = (new Item(83))->setIconCoord(10, 3)->setItemName("paper");
    book = (new Item(84))->setIconCoord(11, 3)->setItemName("book");
    slimeBall = (new Item(85))->setIconCoord(14, 1)->setItemName("slimeball");
    minecartCrate = (new ItemMinecart(86, 1))->setIconCoord(7, 9)->setItemName("minecartChest");
    minecartPowered = (new ItemMinecart(87, 2))->setIconCoord(7, 10)->setItemName("minecartFurnace");
    egg = (new ItemEgg(88))->setIconCoord(12, 0)->setItemName("egg");
    compass = (new Item(89))->setIconCoord(6, 3)->setItemName("compass");
    fishingRod = (new ItemFishingRod(90))->setIconCoord(5, 4)->setItemName("fishingRod");
    pocketSundial = (new Item(91))->setIconCoord(6, 4)->setItemName("clock");
    fishRaw = (new ItemFood(93, 2, 0.3f, false))->setIconCoord(9, 5)->setItemName("fishRaw");
    fishCooked = (new ItemFood(94, 5, 0.6f, false))->setIconCoord(10, 5)->setItemName("fishCooked");
    dyePowder = (new ItemDye(95))->setIconCoord(14, 4)->setItemName("dyePowder");
    bone = (new Item(96))->setIconCoord(12, 1)->setItemName("bone")->setFull3D();
    bed = (new ItemBed(99))->setMaxStackSize(1)->setIconCoord(13, 2)->setItemName("bed");
    cookie = (new ItemFood(101, 1, 0.1f, false))->setIconCoord(12, 5)->setItemName("cookie");
    map = static_cast<ItemMap*>((new ItemMap(102))->setIconCoord(12, 3)->setItemName("map"));
    shears = static_cast<ItemShears*>((new ItemShears(103))->setIconCoord(13, 5)->setItemName("shears"));
    melon = (new ItemFood(104, 2, 0.3f, false))->setIconCoord(13, 6)->setItemName("melon");
    beefRaw = (new ItemFood(107, 3, 0.3f, true))->setIconCoord(9, 6)->setItemName("beefRaw");
    beefCooked = (new ItemFood(108, 8, 0.8f, true))->setIconCoord(10, 6)->setItemName("beefCooked");
    chickenCooked = (new ItemFood(110, 6, 0.6f, true))->setIconCoord(10, 7)->setItemName("chickenCooked");
    enderPearl = (new ItemEnderPearl(112))->setIconCoord(11, 6)->setItemName("enderPearl");
    blazeRod = (new Item(113))->setIconCoord(12, 6)->setItemName("blazeRod");
    goldNugget = (new Item(115))->setIconCoord(12, 7)->setItemName("goldNugget");
    potion = static_cast<ItemPotion*>((new ItemPotion(117))->setIconCoord(13, 8)->setItemName("potion"));
    glassBottle = (new ItemGlassBottle(118))->setIconCoord(12, 8)->setItemName("glassBottle");
    eyeOfEnder = (new ItemEnderEye(125))->setIconCoord(11, 9)->setItemName("eyeOfEnder");
    field_44019_bC = (new ItemMonsterPlacer(127))->setIconCoord(9, 9)->setItemName("monsterPlacer");
    expBottle = (new ItemExpBottle(128))->setIconCoord(11, 10)->setItemName("expBottle");
    fireballCharge = (new ItemFireball(129))->setIconCoord(14, 2)->setItemName("fireball");
    itemFrame = (new ItemHangingEntity(133, 1))->setIconCoord(14, 12)->setItemName("frame");
    netherrackBrick = (new Item(149))->setIconCoord(5, 10)->setItemName("netherbrick");
    record13 = (new ItemRecord(2000, "13"))->setIconCoord(0, 15)->setItemName("record");
    recordCat = (new ItemRecord(2001, "cat"))->setIconCoord(1, 15)->setItemName("record");
    recordBlocks = (new ItemRecord(2002, "blocks"))->setIconCoord(2, 15)->setItemName("record");
    recordChirp = (new ItemRecord(2003, "chirp"))->setIconCoord(3, 15)->setItemName("record");
    recordFar = (new ItemRecord(2004, "far"))->setIconCoord(4, 15)->setItemName("record");
    recordMall = (new ItemRecord(2005, "mall"))->setIconCoord(5, 15)->setItemName("record");
    recordMellohi = (new ItemRecord(2006, "mellohi"))->setIconCoord(6, 15)->setItemName("record");
    recordStal = (new ItemRecord(2007, "stal"))->setIconCoord(7, 15)->setItemName("record");
    recordStrad = (new ItemRecord(2008, "strad"))->setIconCoord(8, 15)->setItemName("record");
    recordWard = (new ItemRecord(2009, "ward"))->setIconCoord(9, 15)->setItemName("record");
    record11 = (new ItemRecord(2010, "11"))->setIconCoord(10, 15)->setItemName("record");
    shovelSteel = (new ItemSpade(0, EnumToolMaterial::Iron))->setIconCoord(2, 5)->setItemName("shovelIron");
    pickaxeSteel = (new ItemPickaxe(1, EnumToolMaterial::Iron))->setIconCoord(2, 6)->setItemName("pickaxeIron");
    axeSteel = (new ItemAxe(2, EnumToolMaterial::Iron))->setIconCoord(2, 7)->setItemName("hatchetIron");
    swordSteel = (new ItemSword(11, EnumToolMaterial::Iron))->setIconCoord(2, 4)->setItemName("swordIron");
    swordWood = (new ItemSword(12, EnumToolMaterial::Wood))->setIconCoord(0, 4)->setItemName("swordWood");
    shovelWood = (new ItemSpade(13, EnumToolMaterial::Wood))->setIconCoord(0, 5)->setItemName("shovelWood");
    pickaxeWood = (new ItemPickaxe(14, EnumToolMaterial::Wood))->setIconCoord(0, 6)->setItemName("pickaxeWood");
    axeWood = (new ItemAxe(15, EnumToolMaterial::Wood))->setIconCoord(0, 7)->setItemName("hatchetWood");
    swordStone = (new ItemSword(16, EnumToolMaterial::Stone))->setIconCoord(1, 4)->setItemName("swordStone");
    shovelStone = (new ItemSpade(17, EnumToolMaterial::Stone))->setIconCoord(1, 5)->setItemName("shovelStone");
    pickaxeStone = (new ItemPickaxe(18, EnumToolMaterial::Stone))->setIconCoord(1, 6)->setItemName("pickaxeStone");
    axeStone = (new ItemAxe(19, EnumToolMaterial::Stone))->setIconCoord(1, 7)->setItemName("hatchetStone");
    swordDiamond = (new ItemSword(20, EnumToolMaterial::Emerald))->setIconCoord(3, 4)->setItemName("swordDiamond");
    shovelDiamond = (new ItemSpade(21, EnumToolMaterial::Emerald))->setIconCoord(3, 5)->setItemName("shovelDiamond");
    pickaxeDiamond = (new ItemPickaxe(22, EnumToolMaterial::Emerald))->setIconCoord(3, 6)->setItemName("pickaxeDiamond");
    axeDiamond = (new ItemAxe(23, EnumToolMaterial::Emerald))->setIconCoord(3, 7)->setItemName("hatchetDiamond");
    swordGold = (new ItemSword(27, EnumToolMaterial::Gold))->setIconCoord(4, 4)->setItemName("swordGold");
    shovelGold = (new ItemSpade(28, EnumToolMaterial::Gold))->setIconCoord(4, 5)->setItemName("shovelGold");
    pickaxeGold = (new ItemPickaxe(29, EnumToolMaterial::Gold))->setIconCoord(4, 6)->setItemName("pickaxeGold");
    axeGold = (new ItemAxe(30, EnumToolMaterial::Gold))->setIconCoord(4, 7)->setItemName("hatchetGold");
    gunpowder = (new Item(33))->setIconCoord(8, 2)->setItemName("sulphur")->setPotionModifier(PotionHelper::gunpowderEffect);
    hoeWood = (new ItemHoe(34, EnumToolMaterial::Wood))->setIconCoord(0, 8)->setItemName("hoeWood");
    hoeStone = (new ItemHoe(35, EnumToolMaterial::Stone))->setIconCoord(1, 8)->setItemName("hoeStone");
    hoeSteel = (new ItemHoe(36, EnumToolMaterial::Iron))->setIconCoord(2, 8)->setItemName("hoeIron");
    hoeDiamond = (new ItemHoe(37, EnumToolMaterial::Emerald))->setIconCoord(3, 8)->setItemName("hoeDiamond");
    hoeGold = (new ItemHoe(38, EnumToolMaterial::Gold))->setIconCoord(4, 8)->setItemName("hoeGold");
    seeds = (new ItemSeeds(39, Block::crops->blockID, Block::tilledField->blockID))->setIconCoord(9, 0)->setItemName("seeds");
    helmetLeather = (new ItemArmor(42, EnumArmorMaterial::Cloth, 0, 0))->setIconCoord(0, 0)->setItemName("helmetCloth");
    plateLeather = (new ItemArmor(43, EnumArmorMaterial::Cloth, 0, 1))->setIconCoord(0, 1)->setItemName("chestplateCloth");
    legsLeather = (new ItemArmor(44, EnumArmorMaterial::Cloth, 0, 2))->setIconCoord(0, 2)->setItemName("leggingsCloth");
    bootsLeather = (new ItemArmor(45, EnumArmorMaterial::Cloth, 0, 3))->setIconCoord(0, 3)->setItemName("bootsCloth");
    helmetChain = (new ItemArmor(46, EnumArmorMaterial::Chain, 1, 0))->setIconCoord(1, 0)->setItemName("helmetChain");
    plateChain = (new ItemArmor(47, EnumArmorMaterial::Chain, 1, 1))->setIconCoord(1, 1)->setItemName("chestplateChain");
    legsChain = (new ItemArmor(48, EnumArmorMaterial::Chain, 1, 2))->setIconCoord(1, 2)->setItemName("leggingsChain");
    bootsChain = (new ItemArmor(49, EnumArmorMaterial::Chain, 1, 3))->setIconCoord(1, 3)->setItemName("bootsChain");
    helmetSteel = (new ItemArmor(50, EnumArmorMaterial::Iron, 2, 0))->setIconCoord(2, 0)->setItemName("helmetIron");
    plateSteel = (new ItemArmor(51, EnumArmorMaterial::Iron, 2, 1))->setIconCoord(2, 1)->setItemName("chestplateIron");
    legsSteel = (new ItemArmor(52, EnumArmorMaterial::Iron, 2, 2))->setIconCoord(2, 2)->setItemName("leggingsIron");
    bootsSteel = (new ItemArmor(53, EnumArmorMaterial::Iron, 2, 3))->setIconCoord(2, 3)->setItemName("bootsIron");
    helmetDiamond = (new ItemArmor(54, EnumArmorMaterial::Diamond, 3, 0))->setIconCoord(3, 0)->setItemName("helmetDiamond");
    plateDiamond = (new ItemArmor(55, EnumArmorMaterial::Diamond, 3, 1))->setIconCoord(3, 1)->setItemName("chestplateDiamond");
    legsDiamond = (new ItemArmor(56, EnumArmorMaterial::Diamond, 3, 2))->setIconCoord(3, 2)->setItemName("leggingsDiamond");
    bootsDiamond = (new ItemArmor(57, EnumArmorMaterial::Diamond, 3, 3))->setIconCoord(3, 3)->setItemName("bootsDiamond");
    helmetGold = (new ItemArmor(58, EnumArmorMaterial::Gold, 4, 0))->setIconCoord(4, 0)->setItemName("helmetGold");
    plateGold = (new ItemArmor(59, EnumArmorMaterial::Gold, 4, 1))->setIconCoord(4, 1)->setItemName("chestplateGold");
    legsGold = (new ItemArmor(60, EnumArmorMaterial::Gold, 4, 2))->setIconCoord(4, 2)->setItemName("leggingsGold");
    bootsGold = (new ItemArmor(61, EnumArmorMaterial::Gold, 4, 3))->setIconCoord(4, 3)->setItemName("bootsGold");
    appleGold = (new ItemAppleGold(66, 4, 1.2f, false))->setAlwaysEdible()->setPotionEffect(Potion::regeneration->id, 5, 0, 1.0f)->setIconCoord(11, 0)->setItemName("appleGold");
    doorWood = (new ItemDoor(68, Material::wood))->setIconCoord(11, 2)->setItemName("doorWood");
    bucketEmpty = (new ItemBucket(69, 0))->setIconCoord(10, 4)->setItemName("bucket");
    bucketWater = (new ItemBucket(70, Block::waterMoving->blockID))->setIconCoord(11, 4)->setItemName("bucketWater")->setContainerItem(bucketEmpty);
    bucketLava = (new ItemBucket(71, Block::lavaMoving->blockID))->setIconCoord(12, 4)->setItemName("bucketLava")->setContainerItem(bucketEmpty);
    doorSteel = (new ItemDoor(74, Material::iron))->setIconCoord(12, 2)->setItemName("doorIron");
    redstone = (new ItemRedstone(75))->setIconCoord(8, 3)->setItemName("redstone")->setPotionModifier(PotionHelper::redstoneEffect);
    bucketMilk = (new ItemBucketMilk(79))->setIconCoord(13, 4)->setItemName("milk")->setContainerItem(bucketEmpty);
    reed = (new ItemReed(82, Block::reed))->setIconCoord(11, 1)->setItemName("reeds");
    lightStoneDust = (new Item(92))->setIconCoord(9, 4)->setItemName("yellowDust")->setPotionModifier(PotionHelper::glowstoneEffect);
    sugar = (new Item(97))->setIconCoord(13, 0)->setItemName("sugar")->setPotionModifier(PotionHelper::sugarEffect);
    cake = (new ItemReed(98, Block::cake))->setMaxStackSize(1)->setIconCoord(13, 1)->setItemName("cake");
    redstoneRepeater = (new ItemReed(100, Block::redstoneRepeaterIdle))->setIconCoord(6, 5)->setItemName("diode");
    pumpkinSeeds = (new ItemSeeds(105, Block::pumpkinStem->blockID, Block::tilledField->blockID))->setIconCoord(13, 3)->setItemName("seeds_pumpkin");
    melonSeeds = (new ItemSeeds(106, Block::melonStem->blockID, Block::tilledField->blockID))->setIconCoord(14, 3)->setItemName("seeds_melon");
    chickenRaw = (new ItemFood(109, 2, 0.3f, true))->setPotionEffect(Potion::hunger->id, 30, 0, 0.3f)->setIconCoord(9, 7)->setItemName("chickenRaw");
    rottenFlesh = (new ItemFood(111, 4, 0.1f, true))->setPotionEffect(Potion::hunger->id, 30, 0, 0.8f)->setIconCoord(11, 5)->setItemName("rottenFlesh");
    ghastTear = (new Item(114))->setIconCoord(11, 7)->setItemName("ghastTear")->setPotionModifier(PotionHelper::ghastTearEffect);
    netherStalkSeeds = (new ItemSeeds(116, Block::netherStalk->blockID, Block::slowSand->blockID))->setIconCoord(13, 7)->setItemName("netherStalkSeeds")->setPotionModifier("+4");
    spiderEye = (new ItemFood(119, 2, 0.8f, false))->setPotionEffect(Potion::poison->id, 5, 0, 1.0f)->setIconCoord(11, 8)->setItemName("spiderEye")->setPotionModifier(PotionHelper::spiderEyeEffect);
    fermentedSpiderEye = (new Item(120))->setIconCoord(10, 8)->setItemName("fermentedSpiderEye")->setPotionModifier(PotionHelper::fermentedSpiderEyeEffect);
    blazePowder = (new Item(121))->setIconCoord(13, 9)->setItemName("blazePowder")->setPotionModifier(PotionHelper::blazePowderEffect);
    magmaCream = (new Item(122))->setIconCoord(13, 10)->setItemName("magmaCream")->setPotionModifier(PotionHelper::magmaCreamEffect);
    brewingStand = (new ItemReed(123, Block::brewingStand))->setIconCoord(12, 10)->setItemName("brewingStand");
    cauldron = (new ItemReed(124, Block::cauldron))->setIconCoord(12, 9)->setItemName("cauldron");
    speckledMelon = (new Item(126))->setIconCoord(9, 8)->setItemName("speckledMelon")->setPotionModifier(PotionHelper::speckledMelonEffect);

    // Items from Pocket Edition
    camera = (new ItemCamera(200))->setIconCoord(2, 15)->setItemName("camera");

    // Custom Items
    quiver = (new ItemQuiver(201))->setIconCoord(6, 2)->setItemName("quiver");
    recordTamed = (new ItemRecord(2011, "tamed", "tamed", "Vimdo"))->setIconCoord(11, 14)->setItemName("record");

    StatList::initStats();
}

} // namespace RevisionEngine
