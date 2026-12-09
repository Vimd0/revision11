#pragma once

#include <map>
#include <string>

namespace RevisionEngine
{

class Achievement;
class Session;
class StatBase;
class StatsSyncher;

typedef std::map<StatBase*, int> StatMap;

// Reads, writes and caches player statistics.
class StatFileWriter
{
public:
    StatFileWriter(Session* session, const std::string& file);

    void readStat(StatBase* statbase, int i);
    StatMap func_27176_a();
    void func_27179_a(const StatMap* map);
    void func_27180_b(const StatMap* map);
    void func_27187_c(const StatMap* map);
    static StatMap* func_27177_a(const std::string& s);
    static std::string func_27185_a(const std::string& s, const std::string& s1, const StatMap& map);
    bool hasAchievementUnlocked(Achievement* achievement);
    bool canUnlockAchievement(Achievement* achievement);
    int writeStat(StatBase* statbase);
    void func_27175_b();
    void syncStats();
    void func_27178_d();

private:
    void writeStatToMap(StatMap& map, StatBase* statbase, int i);

    StatMap field_25102_a;
    StatMap field_25101_b;
    bool field_27189_c;
    StatsSyncher* statsSyncher;
};

} // namespace RevisionEngine
