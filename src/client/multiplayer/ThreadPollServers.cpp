#include "client/multiplayer/ThreadPollServers.h"

#include "client/gui/screens/GuiMultiplayer.h"
#include "world/level/storage/ServerNBTStorage.h"

#include <chrono>
#include <exception>
#include <string>
#include <thread>

namespace RevisionEngine
{

ThreadPollServers::ThreadPollServers(std::shared_ptr<ServerNBTStorage> servernbtstorage) : server(std::move(servernbtstorage))
{
}

void ThreadPollServers::start()
{
    std::shared_ptr<ServerNBTStorage> serverCopy = server;
    std::thread([serverCopy]() {
        serverCopy->motd = "\247" "8Polling..";
        const auto start = std::chrono::high_resolution_clock::now();
        try
        {
            GuiMultiplayer::pollServer(serverCopy.get());
            const auto end = std::chrono::high_resolution_clock::now();
            serverCopy->lag = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / 1000000LL;
        }
        catch (const std::exception& exception)
        {
            serverCopy->lag = -1;
            const std::string what = exception.what();
            if (what.find("resolve") != std::string::npos)
            {
                serverCopy->motd = "\247" "4Can't resolve hostname";
            }
            else if (what.find("Connection timed out") != std::string::npos)
            {
                serverCopy->motd = "\247" "4Can't reach server";
            }
            else if (what.find("Bad message") != std::string::npos || what.find("end of stream") != std::string::npos)
            {
                serverCopy->motd = "\247" "4Communication error";
            }
            else
            {
                serverCopy->motd = "\247" "4Can't reach server";
            }
        }
        catch (...)
        {
            serverCopy->lag = -1;
            serverCopy->motd = "ERROR: <unknown exception>";
        }
        {
            std::lock_guard<std::mutex> lock(GuiMultiplayer::getLock());
            GuiMultiplayer::decrementThreadsPending();
        }
    }).detach();
    delete this;
}

} // namespace RevisionEngine