#include "stats/ThreadStatSyncherSend.h"

#include "stats/StatsSyncher.h"

#include <cstdio>
#include <utility>

namespace RevisionEngine
{

ThreadStatSyncherSend::ThreadStatSyncherSend(StatsSyncher* statssyncher, const StatMap& map) : syncher(statssyncher), field_27233_a(map)
{
}

void ThreadStatSyncherSend::start()
{
    StatsSyncher* s = syncher;
    StatMap m = field_27233_a;
    thread = std::thread(&ThreadStatSyncherSend::runThread, s, std::move(m));
    thread.detach();
    // The worker only uses the captured syncher, so the wrapper is no longer
    // needed (Java's Thread object is garbage collected the same way).
    delete this;
}

void ThreadStatSyncherSend::runThread(StatsSyncher* syncher, StatMap field_27233_a)
{
    try
    {
        StatsSyncher::func_27412_a(syncher, field_27233_a, StatsSyncher::getUnsentDataFile(syncher), StatsSyncher::getUnsentTempFile(syncher), StatsSyncher::getUnsentOldFile(syncher));
    }
    catch (const std::exception&)
    {
        std::fprintf(stderr, "java.lang.Exception\n");
    }
    StatsSyncher::setBusy(syncher, false);
}

} // namespace RevisionEngine
