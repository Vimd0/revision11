#include "server/LanServerList.h"

#include "server/LanServer.h"
#include "server/ThreadLanServerPing.h"

namespace RevisionEngine
{

LanServerList& LanServerList::getInstance()
{
    static LanServerList instance;
    return instance;
}

bool LanServerList::getWasUpdated()
{
    std::lock_guard<std::mutex> guard(mutex);
    return wasUpdated;
}

void LanServerList::setWasNotUpdated()
{
    std::lock_guard<std::mutex> guard(mutex);
    wasUpdated = false;
}

std::vector<std::shared_ptr<LanServer>> LanServerList::getLanServers()
{
    std::lock_guard<std::mutex> guard(mutex);
    return listOfLanServers;
}

void LanServerList::clear()
{
    std::lock_guard<std::mutex> guard(mutex);
    listOfLanServers.clear();
    wasUpdated = false;
}

void LanServerList::handleBroadcast(const std::string& response, const std::string& senderHost)
{
    const std::string motd = ThreadLanServerPing::getMotdFromPingResponse(response);
    std::string address = ThreadLanServerPing::getAdFromPingResponse(response);
    if (address.empty())
    {
        return;
    }

    const std::size_t colon = address.find(':');
    if (colon != std::string::npos && colon > 0)
    {
        // Replace the advertised host with the address the datagram actually
        // came from (mirrors Java func_77551_a).
        address = senderHost + address.substr(colon);
    }

    std::lock_guard<std::mutex> guard(mutex);
    for (std::shared_ptr<LanServer>& server : listOfLanServers)
    {
        if (server->getServerIpPort() == address)
        {
            server->updateLastSeen();
            return;
        }
    }
    listOfLanServers.push_back(std::make_shared<LanServer>(motd, address));
    wasUpdated = true;
}

} // namespace RevisionEngine