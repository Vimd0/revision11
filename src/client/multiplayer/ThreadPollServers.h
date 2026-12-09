#pragma once

#include <memory>

namespace RevisionEngine
{

class ServerNBTStorage;

// Background thread that pings a server for its status.
class ThreadPollServers
{
public:
    explicit ThreadPollServers(std::shared_ptr<ServerNBTStorage> server);

    void start();

private:
    std::shared_ptr<ServerNBTStorage> server;
};

} // namespace RevisionEngine