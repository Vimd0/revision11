#pragma once

#include "server/BanList.h"

#include <filesystem>
#include <set>
#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;
class World;

class ServerConfigurationManager
{
public:
    explicit ServerConfigurationManager(const std::filesystem::path& workingDir);

    void addOp(const std::string& username);
    void removeOp(const std::string& username);
    bool areCommandsAllowed(const std::string& username) const;
    const std::set<std::string>& getOps() const;

    void addToWhiteList(const std::string& username);
    void removeFromWhiteList(const std::string& username);
    const std::set<std::string>& getWhiteListedPlayers() const;
    bool isWhiteListEnabled() const;
    void setWhiteListEnabled(bool enabled);
    void loadWhiteList();
    bool isAllowedToLogin(const std::string& username) const;

    BanList& getBannedPlayers();
    BanList& getBannedIPs();
    const BanList& getBannedPlayers() const;
    const BanList& getBannedIPs() const;

    std::string allowUserToConnect(const std::string& remoteIp, const std::string& username) const;
    std::vector<std::string> getAvailablePlayerDat() const;
    void setPlayersDirectory(const std::filesystem::path& dir);
    void setBanListsActive(bool active);

private:
    void loadOpsList();
    void saveOpsList() const;
    void readWhiteList();
    void saveWhiteList() const;

    std::filesystem::path opsListFile;
    std::filesystem::path whiteListFile;
    std::filesystem::path playersDirectory;
    std::set<std::string> ops;
    std::set<std::string> whiteListedPlayers;
    bool whiteListEnabled;
    BanList bannedPlayers;
    BanList bannedIPs;
};

} // namespace RevisionEngine
