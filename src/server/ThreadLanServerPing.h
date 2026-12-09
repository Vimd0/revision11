#pragma once

#include <string>

namespace RevisionEngine
{

// Sends the LAN announcement for an open world.
class ThreadLanServerPing
{
public:
    static void start(const std::string& motd, const std::string& address);
    static void stop();

    static std::string getPingResponse(const std::string& motd, const std::string& address);
    static std::string getMotdFromPingResponse(const std::string& response);
    static std::string getAdFromPingResponse(const std::string& response);
};

} // namespace RevisionEngine