#include "stats/ThreadStatSyncherReceive.h"

#include "stats/StatsSyncher.h"

#include <cstdio>
#include <filesystem>

namespace RevisionEngine
{

namespace fs = std::filesystem;

ThreadStatSyncherReceive::ThreadStatSyncherReceive(StatsSyncher* statssyncher) : syncher(statssyncher)
{
}

void ThreadStatSyncherReceive::start()
{
    StatsSyncher* s = syncher;
    thread = std::thread(&ThreadStatSyncherReceive::runThread, s);
    thread.detach();
    // The worker only uses the captured syncher, so the wrapper is no longer
    // needed (Java's Thread object is garbage collected the same way).
    delete this;
}

void ThreadStatSyncherReceive::runThread(StatsSyncher* syncher)
{
    try
    {
        const std::shared_ptr<StatMap> pending = StatsSyncher::func_27422_a(syncher);
        if (pending != nullptr)
        {
            StatsSyncher::func_27412_a(syncher, *pending, StatsSyncher::func_27423_b(syncher), StatsSyncher::func_27411_c(syncher), StatsSyncher::func_27413_d(syncher));
        }
        else if (fs::exists(StatsSyncher::func_27423_b(syncher)))
        {
            StatsSyncher::func_27421_a(syncher, StatsSyncher::func_27409_a(syncher, StatsSyncher::func_27423_b(syncher), StatsSyncher::func_27411_c(syncher), StatsSyncher::func_27413_d(syncher)));
        }
    }
    catch (const std::exception&)
    {
        std::fprintf(stderr, "java.lang.Exception\n");
    }
    StatsSyncher::setBusy(syncher, false);
}

} // namespace RevisionEngine
