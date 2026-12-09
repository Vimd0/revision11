#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class StatBase;

// Registry of all general, item and block statistics.
class StatList
{
public:
    static std::map<int, StatBase*> oneShotStats;
    static std::vector<StatBase*> field_25188_a;
    static std::vector<StatBase*> generalStats;
    static std::vector<StatBase*> itemStats;
    static std::vector<StatBase*> objectMineStats;
    static StatBase* startGameStat;
    static StatBase* createWorldStat;
    static StatBase* loadWorldStat;
    static StatBase* joinMultiplayerStat;
    static StatBase* leaveGameStat;
    static StatBase* minutesPlayedStat;
    static StatBase* distanceWalkedStat;
    static StatBase* distanceSwumStat;
    static StatBase* distanceFallenStat;
    static StatBase* distanceClimbedStat;
    static StatBase* distanceFlownStat;
    static StatBase* distanceDoveStat;
    static StatBase* distanceByMinecartStat;
    static StatBase* distanceByBoatStat;
    static StatBase* distanceByPigStat;
    static StatBase* jumpStat;
    static StatBase* dropStat;
    static StatBase* damageDealtStat;
    static StatBase* damageTakenStat;
    static StatBase* deathsStat;
    static StatBase* mobKillsStat;
    static StatBase* playerKillsStat;
    static StatBase* fishCaughtStat;
    static std::array<StatBase*, 256> mineBlockStatArray;
    static std::array<StatBase*, 32000> objectCraftStats;
    static std::array<StatBase*, 32000> objectUseStats;
    static std::array<StatBase*, 32000> objectBreakStats;

    StatList();

    static void func_27360_a();
    static void initBreakableStats();
    static void initStats();
    static StatBase* getOneShotStat(int i);

    static void initializeStatics();

private:
    static bool blockStatsInitialized;
    static bool itemStatsInitialized;

    static void initCraftableStats();
    static std::array<StatBase*, 256> initMinableStats(const std::string& s, int i);
    static std::array<StatBase*, 32000>& initUsableStats(std::array<StatBase*, 32000>& astatbase, const std::string& s, int i, int j, int k);
    static std::array<StatBase*, 32000>& func_25149_b(std::array<StatBase*, 32000>& astatbase, const std::string& s, int i, int j, int k);
    static void replaceAllSimilarBlocks(StatBase** astatbase);
    static void replaceSimilarBlocks(StatBase** astatbase, int i, int j);
};

} // namespace RevisionEngine
