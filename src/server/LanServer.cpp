#include "server/LanServer.h"

#include "network/DataStream.h"

namespace RevisionEngine
{

LanServer::LanServer(const std::string& motd, const std::string& ipPort) : lanServerMotd(motd), lanServerIpPort(ipPort), timeLastSeen(currentTimeMillis())
{
}

const std::string& LanServer::getServerMotd() const
{
    return lanServerMotd;
}

const std::string& LanServer::getServerIpPort() const
{
    return lanServerIpPort;
}

void LanServer::updateLastSeen()
{
    timeLastSeen = currentTimeMillis();
}

long long LanServer::getTimeLastSeen() const
{
    return timeLastSeen;
}

} // namespace RevisionEngine