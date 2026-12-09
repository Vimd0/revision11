#pragma once

#include "stats/StatFileWriter.h"

#include <atomic>
#include <memory>
#include <string>

namespace RevisionEngine
{

class Session;

// Sends and receives player statistics in the background.
class StatsSyncher
{
public:
    StatsSyncher(Session* session, StatFileWriter* statfilewriter, const std::string& file);

    void beginReceiveStats();
    void beginSendStats(const StatMap& map);
    void syncStatsFileWithMap(const StatMap& map);
    bool func_27420_b();
    void func_27425_c();

    static std::shared_ptr<StatMap> func_27422_a(StatsSyncher* statssyncher);
    static const std::string& func_27423_b(StatsSyncher* statssyncher);
    static const std::string& func_27411_c(StatsSyncher* statssyncher);
    static const std::string& func_27413_d(StatsSyncher* statssyncher);
    static void func_27412_a(StatsSyncher* statssyncher, const StatMap& map, const std::string& file, const std::string& file1, const std::string& file2);
    static std::shared_ptr<StatMap> func_27421_a(StatsSyncher* statssyncher, std::shared_ptr<StatMap> map);
    static std::shared_ptr<StatMap> func_27409_a(StatsSyncher* statssyncher, const std::string& file, const std::string& file1, const std::string& file2);
    static bool setBusy(StatsSyncher* statssyncher, bool flag);
    static const std::string& getUnsentDataFile(StatsSyncher* statssyncher);
    static const std::string& getUnsentTempFile(StatsSyncher* statssyncher);
    static const std::string& getUnsentOldFile(StatsSyncher* statssyncher);

private:
    void func_28214_a(const std::string& file, const std::string& s, const std::string& file1);
    StatMap* func_27415_a(const std::string& file, const std::string& file1, const std::string& file2);
    StatMap* func_27408_a(const std::string& file);
    void func_27410_a(const StatMap& map, const std::string& file, const std::string& file1, const std::string& file2);

    std::atomic<bool> isBusy;
    std::shared_ptr<StatMap> field_27437_b;
    std::shared_ptr<StatMap> field_27436_c;
    StatFileWriter* statFileWriter;
    std::string unsentDataFile;
    std::string dataFile;
    std::string unsentTempFile;
    std::string tempFile;
    std::string unsentOldFile;
    std::string oldFile;
    Session* theSession;
    int field_27427_l;
    int field_27426_m;
};

} // namespace RevisionEngine
