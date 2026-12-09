#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <thread>

namespace RevisionEngine
{

class Socket;

// Accepts incoming socket connections for the server.
class ServerListenThread
{
public:
    typedef std::function<void(std::unique_ptr<Socket>)> AcceptCallback;

    // The listener is only referenced; it must outlive the thread.
    ServerListenThread(Socket* listener, AcceptCallback callback);
    ~ServerListenThread();

    bool start();
    void stop();

private:
    void run();

    Socket* listenerSocket;
    AcceptCallback callback;
    std::thread thread;
    std::atomic<bool> stopFlag;
};

} // namespace RevisionEngine