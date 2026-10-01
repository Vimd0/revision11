#include "server/BanList.h"

#include <cctype>
#include <chrono>
#include <fstream>

namespace RevisionEngine
{

namespace
{

std::string toLower(std::string s)
{
    for (char& c : s)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

} // namespace

BanList::BanList(const std::filesystem::path& banFileName) : fileName(banFileName), listActive(true)
{
}

bool BanList::isListActive() const
{
    return listActive;
}

void BanList::setListActive(bool active)
{
    listActive = active;
}

std::map<std::string, BanEntry*>& BanList::getBannedList()
{
    removeExpiredBans();
    return theBanList;
}

bool BanList::isBanned(const std::string& name) const
{
    if (!listActive)
    {
        return false;
    }
    // const_cast mirrors Java: getBannedList removes expired entries lazily.
    const_cast<BanList*>(this)->removeExpiredBans();
    return theBanList.find(toLower(name)) != theBanList.end();
}

BanEntry* BanList::getEntry(const std::string& name) const
{
    const auto it = theBanList.find(toLower(name));
    return it != theBanList.end() ? it->second : nullptr;
}

void BanList::put(BanEntry* entry)
{
    if (entry == nullptr)
    {
        return;
    }
    const std::string key = toLower(entry->getBannedUsername());
    const auto it = theBanList.find(key);
    if (it != theBanList.end())
    {
        delete it->second;
    }
    theBanList[key] = entry;
    saveToFileWithHeader();
}

void BanList::remove(const std::string& name)
{
    const auto it = theBanList.find(toLower(name));
    if (it != theBanList.end())
    {
        delete it->second;
        theBanList.erase(it);
    }
    saveToFileWithHeader();
}

void BanList::removeExpiredBans()
{
    for (auto it = theBanList.begin(); it != theBanList.end();)
    {
        if (it->second != nullptr && it->second->hasBanExpired())
        {
            delete it->second;
            it = theBanList.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void BanList::loadBanList()
{
    if (!std::filesystem::is_regular_file(fileName))
    {
        return;
    }
    std::ifstream in(fileName);
    if (!in.is_open())
    {
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line[0] != '#')
        {
            if (BanEntry* entry = BanEntry::parse(line))
            {
                const std::string key = toLower(entry->getBannedUsername());
                const auto it = theBanList.find(key);
                if (it != theBanList.end())
                {
                    delete it->second;
                }
                theBanList[key] = entry;
            }
        }
    }
}

void BanList::saveToFileWithHeader()
{
    saveToFile(true);
}

void BanList::saveToFile(bool includeHeader) const
{
    const_cast<BanList*>(this)->removeExpiredBans();

    std::ofstream out(fileName, std::ios::trunc);
    if (!out.is_open())
    {
        return;
    }
    if (includeHeader)
    {
        out << "# Updated " << BanEntry::formatDate(std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count())) << " by Minecraft 1.1\n";
        out << "# victim name | ban date | banned by | banned until | reason\n";
        out << "\n";
    }
    for (const auto& entry : theBanList)
    {
        out << entry.second->buildBanString() << "\n";
    }
}

} // namespace RevisionEngine
