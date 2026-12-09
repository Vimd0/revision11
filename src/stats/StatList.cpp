#include "stats/StatList.h"

#include "stats/AchievementList.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockGrass.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/crafting/FurnaceRecipes.h"
#include "world/item/crafting/IRecipe.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "stats/StatBasic.h"
#include "locale/StatCollector.h"
#include "stats/StatCrafting.h"

#include <algorithm>
#include <cstdio>
#include <set>

namespace RevisionEngine
{

std::map<int, StatBase*> StatList::oneShotStats;
std::vector<StatBase*> StatList::field_25188_a;
std::vector<StatBase*> StatList::generalStats;
std::vector<StatBase*> StatList::itemStats;
std::vector<StatBase*> StatList::objectMineStats;
StatBase* StatList::startGameStat = nullptr;
StatBase* StatList::createWorldStat = nullptr;
StatBase* StatList::loadWorldStat = nullptr;
StatBase* StatList::joinMultiplayerStat = nullptr;
StatBase* StatList::leaveGameStat = nullptr;
StatBase* StatList::minutesPlayedStat = nullptr;
StatBase* StatList::distanceWalkedStat = nullptr;
StatBase* StatList::distanceSwumStat = nullptr;
StatBase* StatList::distanceFallenStat = nullptr;
StatBase* StatList::distanceClimbedStat = nullptr;
StatBase* StatList::distanceFlownStat = nullptr;
StatBase* StatList::distanceDoveStat = nullptr;
StatBase* StatList::distanceByMinecartStat = nullptr;
StatBase* StatList::distanceByBoatStat = nullptr;
StatBase* StatList::distanceByPigStat = nullptr;
StatBase* StatList::jumpStat = nullptr;
StatBase* StatList::dropStat = nullptr;
StatBase* StatList::damageDealtStat = nullptr;
StatBase* StatList::damageTakenStat = nullptr;
StatBase* StatList::deathsStat = nullptr;
StatBase* StatList::mobKillsStat = nullptr;
StatBase* StatList::playerKillsStat = nullptr;
StatBase* StatList::fishCaughtStat = nullptr;
std::array<StatBase*, 256> StatList::mineBlockStatArray{};
std::array<StatBase*, 32000> StatList::objectCraftStats{};
std::array<StatBase*, 32000> StatList::objectUseStats{};
std::array<StatBase*, 32000> StatList::objectBreakStats{};
bool StatList::blockStatsInitialized = false;
bool StatList::itemStatsInitialized = false;

namespace
{

void removeFirst(std::vector<StatBase*>& list, StatBase* value)
{
    const std::vector<StatBase*>::iterator it = std::find(list.begin(), list.end(), value);
    if (it != list.end())
    {
        list.erase(it);
    }
}

} // namespace

StatList::StatList() = default;

void StatList::func_27360_a()
{
}

void StatList::initializeStatics()
{
    static bool staticsInitialized = false;
    if (staticsInitialized)
    {
        return;
    }
    staticsInitialized = true;

    startGameStat = (new StatBasic(1000, "stat.startGame"))->initIndependentStat()->registerStat();
    createWorldStat = (new StatBasic(1001, "stat.createWorld"))->initIndependentStat()->registerStat();
    loadWorldStat = (new StatBasic(1002, "stat.loadWorld"))->initIndependentStat()->registerStat();
    joinMultiplayerStat = (new StatBasic(1003, "stat.joinMultiplayer"))->initIndependentStat()->registerStat();
    leaveGameStat = (new StatBasic(1004, "stat.leaveGame"))->initIndependentStat()->registerStat();
    jumpStat = (new StatBasic(2010, "stat.jump"))->initIndependentStat()->registerStat();
    dropStat = (new StatBasic(2011, "stat.drop"))->initIndependentStat()->registerStat();
    damageDealtStat = (new StatBasic(2020, "stat.damageDealt"))->registerStat();
    damageTakenStat = (new StatBasic(2021, "stat.damageTaken"))->registerStat();
    deathsStat = (new StatBasic(2022, "stat.deaths"))->registerStat();
    mobKillsStat = (new StatBasic(2023, "stat.mobKills"))->registerStat();
    playerKillsStat = (new StatBasic(2024, "stat.playerKills"))->registerStat();
    fishCaughtStat = (new StatBasic(2025, "stat.fishCaught"))->registerStat();
    mineBlockStatArray = initMinableStats("stat.mineBlock", 0x1000000);
    minutesPlayedStat = (new StatBasic(1100, "stat.playOneMinute", StatBase::timeStatType))->initIndependentStat()->registerStat();
    distanceWalkedStat = (new StatBasic(2000, "stat.walkOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceSwumStat = (new StatBasic(2001, "stat.swimOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceFallenStat = (new StatBasic(2002, "stat.fallOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceClimbedStat = (new StatBasic(2003, "stat.climbOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceFlownStat = (new StatBasic(2004, "stat.flyOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceDoveStat = (new StatBasic(2005, "stat.diveOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceByMinecartStat = (new StatBasic(2006, "stat.minecartOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceByBoatStat = (new StatBasic(2007, "stat.boatOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
    distanceByPigStat = (new StatBasic(2008, "stat.pigOneCm", StatBase::distanceStatType))->initIndependentStat()->registerStat();
}

void StatList::initBreakableStats()
{
    initializeStatics();
    objectUseStats = initUsableStats(objectUseStats, "stat.useItem", 0x1020000, 0, static_cast<int>(Block::blocksList.size()));
    objectBreakStats = func_25149_b(objectBreakStats, "stat.breakItem", 0x1030000, 0, static_cast<int>(Block::blocksList.size()));
    blockStatsInitialized = true;
    initCraftableStats();
}

void StatList::initStats()
{
    initializeStatics();
    AchievementList::func_27374_a();
    objectUseStats = initUsableStats(objectUseStats, "stat.useItem", 0x1020000, static_cast<int>(Block::blocksList.size()), 32000);
    objectBreakStats = func_25149_b(objectBreakStats, "stat.breakItem", 0x1030000, static_cast<int>(Block::blocksList.size()), 32000);
    itemStatsInitialized = true;
    initCraftableStats();
}

void StatList::initCraftableStats()
{
    if (!blockStatsInitialized || !itemStatsInitialized)
    {
        return;
    }
    std::set<int> hashset;
    const std::vector<IRecipe*>& recipeList = CraftingManager::getInstance()->getRecipeList();
    for (const IRecipe* irecipe : recipeList)
    {
        hashset.insert(irecipe->getRecipeOutput()->itemID);
    }
    const std::map<int, ItemStack*>& smeltingList = FurnaceRecipes::smelting()->getSmeltingList();
    for (const std::map<int, ItemStack*>::value_type& kv : smeltingList)
    {
        hashset.insert(kv.second->itemID);
    }
    objectCraftStats = std::array<StatBase*, 32000>{};
    for (const int integer : hashset)
    {
        if (Item::itemsList[static_cast<std::size_t>(integer)] != nullptr)
        {
            const std::string s = StatCollector::translateToLocalFormatted("stat.craftItem", { Item::itemsList[static_cast<std::size_t>(integer)]->getStatName() });
            objectCraftStats[static_cast<std::size_t>(integer)] = (new StatCrafting(0x1010000 + integer, s, integer))->registerStat();
        }
    }
    replaceAllSimilarBlocks(objectCraftStats.data());
}

std::array<StatBase*, 256> StatList::initMinableStats(const std::string& s, int i)
{
    std::array<StatBase*, 256> astatbase{};
    for (int j = 0; j < 256; j++)
    {
        if (Block::blocksList[static_cast<std::size_t>(j)] != nullptr && Block::blocksList[static_cast<std::size_t>(j)]->getEnableStats())
        {
            const std::string s1 = StatCollector::translateToLocalFormatted(s, { Block::blocksList[static_cast<std::size_t>(j)]->translateBlockName() });
            astatbase[static_cast<std::size_t>(j)] = (new StatCrafting(i + j, s1, j))->registerStat();
            objectMineStats.push_back(static_cast<StatCrafting*>(astatbase[static_cast<std::size_t>(j)]));
        }
    }
    replaceAllSimilarBlocks(astatbase.data());
    return astatbase;
}

std::array<StatBase*, 32000>& StatList::initUsableStats(std::array<StatBase*, 32000>& astatbase, const std::string& s, int i, int j, int k)
{
    for (int l = j; l < k; l++)
    {
        if (Item::itemsList[static_cast<std::size_t>(l)] == nullptr)
        {
            continue;
        }
        const std::string s1 = StatCollector::translateToLocalFormatted(s, { Item::itemsList[static_cast<std::size_t>(l)]->getStatName() });
        astatbase[static_cast<std::size_t>(l)] = (new StatCrafting(i + l, s1, l))->registerStat();
        if (l >= static_cast<int>(Block::blocksList.size()))
        {
            itemStats.push_back(static_cast<StatCrafting*>(astatbase[static_cast<std::size_t>(l)]));
        }
    }
    replaceAllSimilarBlocks(astatbase.data());
    return astatbase;
}

std::array<StatBase*, 32000>& StatList::func_25149_b(std::array<StatBase*, 32000>& astatbase, const std::string& s, int i, int j, int k)
{
    for (int l = j; l < k; l++)
    {
        if (Item::itemsList[static_cast<std::size_t>(l)] != nullptr && Item::itemsList[static_cast<std::size_t>(l)]->isDamageable())
        {
            const std::string s1 = StatCollector::translateToLocalFormatted(s, { Item::itemsList[static_cast<std::size_t>(l)]->getStatName() });
            astatbase[static_cast<std::size_t>(l)] = (new StatCrafting(i + l, s1, l))->registerStat();
        }
    }
    replaceAllSimilarBlocks(astatbase.data());
    return astatbase;
}

void StatList::replaceAllSimilarBlocks(StatBase** astatbase)
{
    replaceSimilarBlocks(astatbase, Block::waterStill->blockID, Block::waterMoving->blockID);
    replaceSimilarBlocks(astatbase, Block::lavaStill->blockID, Block::lavaStill->blockID);
    replaceSimilarBlocks(astatbase, Block::pumpkinLantern->blockID, Block::pumpkin->blockID);
    replaceSimilarBlocks(astatbase, Block::stoneOvenActive->blockID, Block::stoneOvenIdle->blockID);
    replaceSimilarBlocks(astatbase, Block::oreRedstoneGlowing->blockID, Block::oreRedstone->blockID);
    replaceSimilarBlocks(astatbase, Block::redstoneRepeaterActive->blockID, Block::redstoneRepeaterIdle->blockID);
    replaceSimilarBlocks(astatbase, Block::torchRedstoneActive->blockID, Block::torchRedstoneIdle->blockID);
    replaceSimilarBlocks(astatbase, Block::mushroomRed->blockID, Block::mushroomBrown->blockID);
    replaceSimilarBlocks(astatbase, Block::stairDouble->blockID, Block::stairSingle->blockID);
    replaceSimilarBlocks(astatbase, Block::grass->blockID, Block::dirt->blockID);
    replaceSimilarBlocks(astatbase, Block::tilledField->blockID, Block::dirt->blockID);
}

void StatList::replaceSimilarBlocks(StatBase** astatbase, int i, int j)
{
    if (astatbase[i] != nullptr && astatbase[j] == nullptr)
    {
        astatbase[j] = astatbase[i];
        return;
    }
    removeFirst(field_25188_a, astatbase[i]);
    removeFirst(objectMineStats, astatbase[i]);
    removeFirst(generalStats, astatbase[i]);
    astatbase[i] = astatbase[j];
}

StatBase* StatList::getOneShotStat(int i)
{
    const std::map<int, StatBase*>::const_iterator it = oneShotStats.find(i);
    if (it == oneShotStats.end())
    {
        return nullptr;
    }
    return it->second;
}

} // namespace RevisionEngine
