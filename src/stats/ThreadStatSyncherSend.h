#pragma once

#include "stats/StatFileWriter.h"

#include <thread>

namespace RevisionEngine
{

class StatsSyncher;

// Background thread that sends player statistics.
class ThreadStatSyncherSend
{
public:
    ThreadStatSyncherSend(StatsSyncher* statssyncher, const StatMap& map);

    void start();

private:
    static void runThread(StatsSyncher* syncher, StatMap field_27233_a);

    StatsSyncher* syncher;
    StatMap field_27233_a;
    std::thread thread;
};

} // namespace RevisionEngine
