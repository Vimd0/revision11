#pragma once

#include <thread>

namespace RevisionEngine
{

class StatsSyncher;

// Background thread that receives player statistics.
class ThreadStatSyncherReceive
{
public:
    explicit ThreadStatSyncherReceive(StatsSyncher* statssyncher);

    void start();

private:
    static void runThread(StatsSyncher* syncher);

    StatsSyncher* syncher;
    std::thread thread;
};

} // namespace RevisionEngine
