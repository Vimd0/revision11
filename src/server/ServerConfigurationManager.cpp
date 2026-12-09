#include "server/ServerConfigurationManager.h"

#include "client/Minecraft.h"
#include "client/Session.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

#include <algorithm>
#include <fstream>
#include <iterator>

namespace RevisionEngine
{

namespace
{

std::string toLower(const std::string& s)
{
    std::string out;
    out.reserve(s.size());
    for (char c : s)
    {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return out;
}

} // namespace

ServerConfigurationManager::ServerConfigurationManager(const std::filesystem::path& workingDir) : whiteListEnabled(false), bannedPlayers(workingDir / "banned-players.txt"), bannedIPs(workingDir / "banned-ips.txt")
{

    opsListFile = workingDir / "ops.txt";
    whiteListFile = workingDir / "white-list.txt";
    loadOpsList();
    readWhiteList();
    bannedPlayers.loadBanList();
    bannedIPs.loadBanList();

    // DedicatedPlayerList ctor: rewrite each list right after loading.
    saveOpsList();
    bannedPlayers.saveToFileWithHeader();
    bannedIPs.saveToFileWithHeader();
    if (!std::filesystem::exists(whiteListFile))
    {
        saveWhiteList();
    }
}

void ServerConfigurationManager::setBanListsActive(bool active)
{
    bannedPlayers.setListActive(active);
    bannedIPs.setListActive(active);
}

void ServerConfigurationManager::addOp(const std::string& username)
{
    // ServerConfigurationManager.addOp: ops.add(par1Str.trim().toLowerCase())
    ops.insert(toLower(username));
    saveOpsList();
}

void ServerConfigurationManager::removeOp(const std::string& username)
{
    ops.erase(toLower(username));
    saveOpsList();
}

bool ServerConfigurationManager::areCommandsAllowed(const std::string& username) const
{
    if (ops.count(toLower(username)) != 0)
    {
        return true;
    }
    // Java: || (mcServer.isSinglePlayer() && worldServers[0].getWorldInfo().areCommandsAllowed() && getServerOwner().equalsIgnoreCase(name))
    const client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr && mc->theWorld->getWorldInfo()->areCommandsAllowed() && mc->session != nullptr && toLower(mc->session->username) == toLower(username))
    {
        return true;
    }
    return false;
}

const std::set<std::string>& ServerConfigurationManager::getOps() const
{
    return ops;
}

void ServerConfigurationManager::addToWhiteList(const std::string& username)
{
    whiteListedPlayers.insert(toLower(username));
    saveWhiteList();
}

void ServerConfigurationManager::removeFromWhiteList(const std::string& username)
{
    whiteListedPlayers.erase(toLower(username));
    saveWhiteList();
}

const std::set<std::string>& ServerConfigurationManager::getWhiteListedPlayers() const
{
    return whiteListedPlayers;
}

bool ServerConfigurationManager::isWhiteListEnabled() const
{
    return whiteListEnabled;
}

void ServerConfigurationManager::setWhiteListEnabled(bool enabled)
{
    whiteListEnabled = enabled;
}

void ServerConfigurationManager::loadWhiteList()
{
    readWhiteList();
}

bool ServerConfigurationManager::isAllowedToLogin(const std::string& username) const
{
    const std::string lower = toLower(username);
    return !whiteListEnabled || areCommandsAllowed(lower) || whiteListedPlayers.count(lower) != 0;
}

BanList& ServerConfigurationManager::getBannedPlayers()
{
    return bannedPlayers;
}

BanList& ServerConfigurationManager::getBannedIPs()
{
    return bannedIPs;
}

const BanList& ServerConfigurationManager::getBannedPlayers() const
{
    return bannedPlayers;
}

const BanList& ServerConfigurationManager::getBannedIPs() const
{
    return bannedIPs;
}

std::string ServerConfigurationManager::allowUserToConnect(
    const std::string& remoteIp, const std::string& username) const
{
    if (bannedPlayers.isBanned(username))
    {
        const BanEntry* entry = bannedPlayers.getEntry(username);
        std::string out = "You are banned from this server!\nReason: " + entry->getBanReason();
        if (entry != nullptr && !entry->getBanEndDate().empty())
        {
            out += "\nYour ban will be removed on " + BanEntry::formatDate(entry->getBanEndDate());
        }
        return out;
    }
    if (!isAllowedToLogin(username))
    {
        return "You are not white-listed on this server!";
    }
    if (bannedIPs.isBanned(remoteIp))
    {
        const BanEntry* entry = bannedIPs.getEntry(remoteIp);
        std::string out = "Your IP address is banned from this server!\nReason: " + entry->getBanReason();
        if (entry != nullptr && !entry->getBanEndDate().empty())
        {
            out += "\nYour ban will be removed on " + BanEntry::formatDate(entry->getBanEndDate());
        }
        return out;
    }
    return "";
}

std::vector<std::string> ServerConfigurationManager::getAvailablePlayerDat() const
{
    std::vector<std::string> names;
    std::error_code ec;
    if (playersDirectory.empty() || !std::filesystem::is_directory(playersDirectory, ec))
    {
        return names;
    }
    for (const std::filesystem::directory_entry& item :
        std::filesystem::directory_iterator(playersDirectory, ec))
    {
        if (item.is_regular_file())
        {
            std::string name = item.path().filename().string();
            if (name.size() > 4 && name.substr(name.size() - 4) == ".dat")
            {
                names.push_back(name.substr(0, name.size() - 4));
            }
        }
    }
    return names;
}

void ServerConfigurationManager::setPlayersDirectory(const std::filesystem::path& dir)
{
    playersDirectory = dir;
}

void ServerConfigurationManager::loadOpsList()
{
    ops.clear();
    std::ifstream in(opsListFile);
    if (!in.is_open())
    {
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty())
        {
            ops.insert(toLower(line));
        }
    }
}

void ServerConfigurationManager::saveOpsList() const
{
    std::ofstream out(opsListFile, std::ios::trunc);
    if (!out.is_open())
    {
        return;
    }
    for (const std::string& op : ops)
    {
        out << op << "\n";
    }
}

void ServerConfigurationManager::readWhiteList()
{
    whiteListedPlayers.clear();
    std::ifstream in(whiteListFile);
    if (!in.is_open())
    {
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty())
        {
            whiteListedPlayers.insert(toLower(line));
        }
    }
}

void ServerConfigurationManager::saveWhiteList() const
{
    std::ofstream out(whiteListFile, std::ios::trunc);
    if (!out.is_open())
    {
        return;
    }
    for (const std::string& player : whiteListedPlayers)
    {
        out << player << "\n";
    }
}

} // namespace RevisionEngine
