#pragma once

#include <string>

namespace RevisionEngine
{

class LanServer
{
public:
    LanServer(const std::string& motd, const std::string& ipPort);

    const std::string& getServerMotd() const;
    const std::string& getServerIpPort() const;
    void updateLastSeen();
    long long getTimeLastSeen() const;

private:
    std::string lanServerMotd;
    std::string lanServerIpPort;
    long long timeLastSeen;
};

} // namespace RevisionEngine