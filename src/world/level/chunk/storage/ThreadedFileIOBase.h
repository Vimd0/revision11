#pragma once

#include <atomic>
#include <mutex>
#include <thread>
#include <vector>

#include "world/level/chunk/storage/IThreadedFileIO.h"

namespace RevisionEngine
{

// Background thread that runs queued writes in order.
class ThreadedFileIOBase
{
public:
    static ThreadedFileIOBase& threadedIOInstance();

    void run();
    void queueIO(IThreadedFileIO* ithreadedfileio);
    void waitForFinish();

private:
    ThreadedFileIOBase();
    ThreadedFileIOBase(const ThreadedFileIOBase&) = delete;
    ThreadedFileIOBase& operator=(const ThreadedFileIOBase&) = delete;

    void func_40568_b();
    int queueSize();
    IThreadedFileIO* queueGet(int i);
    void queueRemove(int i);
    bool queueIsEmpty();

    std::vector<IThreadedFileIO*> threadedIOQueue;
    std::mutex queueMutex;
    std::atomic<long long> writeQueuedCounter;
    std::atomic<long long> savedIOCounter;
    std::atomic<bool> isThreadWaiting;
    std::thread workerThread;
};

} // namespace RevisionEngine
