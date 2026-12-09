#pragma once

#include <string>

namespace RevisionEngine
{

// One banned player entry with reason, source and expiry.
class BanEntry
{
public:
    explicit BanEntry(const std::string& username);

    const std::string& getBannedUsername() const;
    void setBanStartDate(const std::string& formattedDate); // empty = start ban now
    void setBannedBy(const std::string& s);
    const std::string& getBanEndDate() const;
    // True when the end date passed (never true for "Forever" bans).
    bool hasBanExpired() const;
    void setBanReason(const std::string& s);
    const std::string& getBanReason() const;

    std::string buildBanString() const;

    // Parses a file row; returns nullptr for lines shorter than Java's 2-char minimum.
    static BanEntry* parse(const std::string& line);

    // "yyyy-MM-dd HH:mm:ss Z" (Java BanEntry.dateFormat).
    static std::string formatDate(const std::string& millisSinceEpoch);
    static bool parseDate(const std::string& text, std::string& millisSinceEpochOut);

private:
    std::string username;
    std::string banStartDate; // millis since epoch as text; "" = now
    std::string bannedBy;
    std::string banEndDate; // millis since epoch as text; "" = forever
    std::string reason;
};

} // namespace RevisionEngine
