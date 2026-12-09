#include "world/level/chunk/storage/ThreadedFileIOBase.h"

#include <algorithm>
#include <chrono>

namespace RevisionEngine
{

ThreadedFileIOBase::ThreadedFileIOBase() : writeQueuedCounter(0LL), savedIOCounter(0LL), isThreadWaiting(false)
{
    workerThread = std::thread([this]
    {
        run();
    });
    workerThread.detach();
}

ThreadedFileIOBase& ThreadedFileIOBase::threadedIOInstance()
{
    static ThreadedFileIOBase* instance = new ThreadedFileIOBase();
    return *instance;
}

void ThreadedFileIOBase::run()
{
    for (;;)
    {
        func_40568_b();
    }
}

void ThreadedFileIOBase::func_40568_b()
{
    for (int i = 0; i < queueSize(); i++)
    {
        IThreadedFileIO* ithreadedfileio = queueGet(i);
        bool flag = ithreadedfileio->writeNextIO();
        if (!flag)
        {
            queueRemove(i);
            i--;
            savedIOCounter++;
        }
        if (!isThreadWaiting)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        else
        {
            std::this_thread::yield();
        }
    }
    if (queueIsEmpty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
    }
}

void ThreadedFileIOBase::queueIO(IThreadedFileIO* ithreadedfileio)
{
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        if (std::find(threadedIOQueue.begin(), threadedIOQueue.end(), ithreadedfileio) != threadedIOQueue.end())
        {
            return;
        }
        writeQueuedCounter++;
        threadedIOQueue.push_back(ithreadedfileio);
    }
}

void ThreadedFileIOBase::waitForFinish()
{
    isThreadWaiting = true;
    while (writeQueuedCounter != savedIOCounter)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    isThreadWaiting = false;
}

int ThreadedFileIOBase::queueSize()
{
    std::lock_guard<std::mutex> lock(queueMutex);
    return static_cast<int>(threadedIOQueue.size());
}

IThreadedFileIO* ThreadedFileIOBase::queueGet(int i)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    return threadedIOQueue[i];
}

void ThreadedFileIOBase::queueRemove(int i)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    threadedIOQueue.erase(threadedIOQueue.begin() + i);
}

bool ThreadedFileIOBase::queueIsEmpty()
{
    std::lock_guard<std::mutex> lock(queueMutex);
    return threadedIOQueue.empty();
}

} // namespace RevisionEngine
