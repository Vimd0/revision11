#include "stats/StatsSyncher.h"

#include "common/Session.h"
#include "stats/StatBase.h"
#include "stats/StatFileWriter.h"
#include "stats/ThreadStatSyncherReceive.h"
#include "stats/ThreadStatSyncherSend.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <thread>

namespace RevisionEngine
{

namespace fs = std::filesystem;

namespace
{

std::string toLowerCase(const std::string& s)
{
    std::string out = s;
    for (char& c : out)
    {
        if (c >= 'A' && c <= 'Z')
        {
            c += 'a' - 'A';
        }
    }
    return out;
}

} // namespace

StatsSyncher::StatsSyncher(Session* session, StatFileWriter* statfilewriter, const std::string& file)
{
    isBusy = false;
    field_27437_b = nullptr;
    field_27436_c = nullptr;
    field_27427_l = 0;
    field_27426_m = 0;
    const std::string lowerName = toLowerCase(session->username);
    unsentDataFile = file + "/stats_" + lowerName + "_unsent.dat";
    dataFile = file + "/stats_" + lowerName + ".dat";
    unsentOldFile = file + "/stats_" + lowerName + "_unsent.old";
    oldFile = file + "/stats_" + lowerName + ".old";
    unsentTempFile = file + "/stats_" + lowerName + "_unsent.tmp";
    tempFile = file + "/stats_" + lowerName + ".tmp";
    if (toLowerCase(session->username) != session->username)
    {
        func_28214_a(file, "stats_" + session->username + "_unsent.dat", unsentDataFile);
        func_28214_a(file, "stats_" + session->username + ".dat", dataFile);
        func_28214_a(file, "stats_" + session->username + "_unsent.old", unsentOldFile);
        func_28214_a(file, "stats_" + session->username + ".old", oldFile);
        func_28214_a(file, "stats_" + session->username + "_unsent.tmp", unsentTempFile);
        func_28214_a(file, "stats_" + session->username + ".tmp", tempFile);
    }
    statFileWriter = statfilewriter;
    theSession = session;
    if (fs::exists(unsentDataFile))
    {
        StatMap* loaded = func_27415_a(unsentDataFile, unsentTempFile, unsentOldFile);
        statfilewriter->func_27179_a(loaded);
        delete loaded;
    }
    beginReceiveStats();
}

void StatsSyncher::func_28214_a(const std::string& file, const std::string& s, const std::string& file1)
{
    const std::string file2 = file + "/" + s;
    if (fs::exists(file2) && !fs::is_directory(file2) && !fs::exists(file1))
    {
        std::error_code ec;
        fs::rename(file2, file1, ec);
    }
}

StatMap* StatsSyncher::func_27415_a(const std::string& file, const std::string& file1, const std::string& file2)
{
    if (fs::exists(file))
    {
        return func_27408_a(file);
    }
    if (fs::exists(file2))
    {
        return func_27408_a(file2);
    }
    if (fs::exists(file1))
    {
        return func_27408_a(file1);
    }
    return nullptr;
}

StatMap* StatsSyncher::func_27408_a(const std::string& file)
{
    try
    {
        std::ifstream bufferedreader(file, std::ios::binary);
        std::string stringbuilder;
        std::string s;
        while (std::getline(bufferedreader, s))
        {
            if (!s.empty() && s[s.size() - 1] == '\r')
            {
                s.erase(s.size() - 1);
            }
            stringbuilder.append(s);
        }
        return StatFileWriter::func_27177_a(stringbuilder);
    }
    catch (const std::exception&)
    {
        std::fprintf(stderr, "java.lang.Exception\n");
    }
    return nullptr;
}

void StatsSyncher::func_27410_a(const StatMap& map, const std::string& file, const std::string& file1, const std::string& file2)
{
    {
        std::ofstream printwriter(file1, std::ios::binary | std::ios::trunc);
        if (!printwriter)
        {
            throw std::runtime_error("java.io.IOException");
        }
        printwriter << StatFileWriter::func_27185_a(theSession->username, "local", map);
    }
    if (fs::exists(file2))
    {
        std::error_code ec;
        fs::remove(file2, ec);
    }
    if (fs::exists(file))
    {
        std::error_code ec;
        fs::rename(file, file2, ec);
    }
    std::error_code ec;
    fs::rename(file1, file, ec);
}

void StatsSyncher::beginReceiveStats()
{
    if (isBusy)
    {
        throw std::runtime_error("IllegalStateException: Can't get stats from server while StatsSyncher is busy!");
    }
    field_27427_l = 100;
    isBusy = true;
    (new ThreadStatSyncherReceive(this))->start();
}

void StatsSyncher::beginSendStats(const StatMap& map)
{
    if (isBusy)
    {
        throw std::runtime_error("IllegalStateException: Can't save stats while StatsSyncher is busy!");
    }
    field_27427_l = 100;
    isBusy = true;
    (new ThreadStatSyncherSend(this, map))->start();
}

void StatsSyncher::syncStatsFileWithMap(const StatMap& map)
{
    for (int i = 30; isBusy && --i > 0;)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    isBusy = true;
    try
    {
        func_27410_a(map, unsentDataFile, unsentTempFile, unsentOldFile);
    }
    catch (const std::exception&)
    {
        std::fprintf(stderr, "java.lang.Exception\n");
    }
    isBusy = false;
}

bool StatsSyncher::func_27420_b()
{
    return field_27427_l <= 0 && !isBusy && std::atomic_load(&field_27436_c) == nullptr;
}

void StatsSyncher::func_27425_c()
{
    if (field_27427_l > 0)
    {
        field_27427_l--;
    }
    if (field_27426_m > 0)
    {
        field_27426_m--;
    }
    const std::shared_ptr<StatMap> received = std::atomic_exchange(&field_27436_c, std::shared_ptr<StatMap>());
    if (received != nullptr)
    {
        statFileWriter->func_27187_c(received.get());
    }
    const std::shared_ptr<StatMap> pending = std::atomic_exchange(&field_27437_b, std::shared_ptr<StatMap>());
    if (pending != nullptr)
    {
        statFileWriter->func_27180_b(pending.get());
    }
}

std::shared_ptr<StatMap> StatsSyncher::func_27422_a(StatsSyncher* statssyncher)
{
    return std::atomic_load(&statssyncher->field_27437_b);
}

const std::string& StatsSyncher::func_27423_b(StatsSyncher* statssyncher)
{
    return statssyncher->dataFile;
}

const std::string& StatsSyncher::func_27411_c(StatsSyncher* statssyncher)
{
    return statssyncher->tempFile;
}

const std::string& StatsSyncher::func_27413_d(StatsSyncher* statssyncher)
{
    return statssyncher->oldFile;
}

void StatsSyncher::func_27412_a(StatsSyncher* statssyncher, const StatMap& map, const std::string& file, const std::string& file1, const std::string& file2)
{
    statssyncher->func_27410_a(map, file, file1, file2);
}

std::shared_ptr<StatMap> StatsSyncher::func_27421_a(StatsSyncher* statssyncher, std::shared_ptr<StatMap> map)
{
    std::atomic_store(&statssyncher->field_27437_b, map);
    return map;
}

std::shared_ptr<StatMap> StatsSyncher::func_27409_a(StatsSyncher* statssyncher, const std::string& file, const std::string& file1, const std::string& file2)
{
    return std::shared_ptr<StatMap>(statssyncher->func_27415_a(file, file1, file2));
}

bool StatsSyncher::setBusy(StatsSyncher* statssyncher, bool flag)
{
    statssyncher->isBusy = flag;
    return flag;
}

const std::string& StatsSyncher::getUnsentDataFile(StatsSyncher* statssyncher)
{
    return statssyncher->unsentDataFile;
}

const std::string& StatsSyncher::getUnsentTempFile(StatsSyncher* statssyncher)
{
    return statssyncher->unsentTempFile;
}

const std::string& StatsSyncher::getUnsentOldFile(StatsSyncher* statssyncher)
{
    return statssyncher->unsentOldFile;
}

} // namespace RevisionEngine
