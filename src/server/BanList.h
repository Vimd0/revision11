#pragma once

#include "server/BanEntry.h"

#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

// List of banned players, saved to banned-players.txt.
class BanList
{
public:
    explicit BanList(const std::filesystem::path& fileName);

    bool isListActive() const;
    void setListActive(bool active);

    // Removes expired bans first (Java semantics).
    std::map<std::string, BanEntry*>& getBannedList();
    bool isBanned(const std::string& name) const;
    BanEntry* getEntry(const std::string& name) const;

    void put(BanEntry* entry); // takes ownership
    void remove(const std::string& name);

    void loadBanList();
    void saveToFileWithHeader();

private:
    void removeExpiredBans();
    void saveToFile(bool includeHeader) const;

    std::map<std::string, BanEntry*> theBanList; // key = lowercase name
    std::filesystem::path fileName;
    bool listActive;
};

} // namespace RevisionEngine
