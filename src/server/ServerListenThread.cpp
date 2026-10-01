#include "server/ServerListenThread.h"

#include "network/Socket.h"

#include <chrono>

namespace RevisionEngine
{

ServerListenThread::ServerListenThread(Socket* listener, AcceptCallback callback) : listenerSocket(listener), callback(std::move(callback)), stopFlag(false)
{
}

ServerListenThread::~ServerListenThread()
{
    stop();
}

bool ServerListenThread::start()
{
    if (thread.joinable())
    {
        return false;
    }
    stopFlag = false;
    thread = std::thread(&ServerListenThread::run, this);
    return true;
}

void ServerListenThread::stop()
{
    stopFlag = true;
    if (listenerSocket != nullptr)
    {
        listenerSocket->close();
    }
    if (thread.joinable())
    {
        thread.join();
    }
}

void ServerListenThread::run()
{
    while (!stopFlag)
    {
        std::unique_ptr<Socket> client = listenerSocket->accept();
        if (client == nullptr)
        {
            if (stopFlag || !listenerSocket->isListening())
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }
        if (callback)
        {
            callback(std::move(client));
        }
    }
}

} // namespace RevisionEngine