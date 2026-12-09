#pragma once

#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace RevisionEngine
{

class LanServer;

// LAN worlds found by the discovery thread.
class LanServerList
{
public:
    static LanServerList& getInstance();

    bool getWasUpdated();
    void setWasNotUpdated();

    std::vector<std::shared_ptr<LanServer>> getLanServers();

    void clear();
    void handleBroadcast(const std::string& response, const std::string& senderHost);

private:
    LanServerList() = default;

    std::mutex mutex;
    std::vector<std::shared_ptr<LanServer>> listOfLanServers;
    bool wasUpdated = false;
};

} // namespace RevisionEngine