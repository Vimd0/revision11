#include "server/BanEntry.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <vector>

namespace RevisionEngine
{

namespace
{

std::int64_t nowMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::system_clock::now().time_since_epoch())
        .count();
}

// "yyyy-MM-dd HH:mm:ss Z" — BanEntry.dateFormat (1.5.2), with a numeric zone offset.
std::string formatMillis(std::int64_t millis)
{
    const std::time_t seconds = static_cast<std::time_t>(millis / 1000);
    std::tm localTm;
#ifdef _WIN32
    localtime_s(&localTm, &seconds);
#else
    localtime_r(&seconds, &localTm);
#endif

    // Zone offset in minutes, matching Java's "+HHMM" rendering.
#ifdef _WIN32
    std::tm utcTm;
    gmtime_s(&utcTm, &seconds);
    const std::time_t asUtc = _mkgmtime(&utcTm);
#else
    std::tm utcTm = *std::gmtime(&seconds);
    const std::time_t asUtc = timegm(&utcTm);
#endif
    int offsetMinutes = static_cast<int>(std::mktime(&localTm) - asUtc) / 60;
    const bool negative = offsetMinutes < 0;
    const int absMinutes = negative ? -offsetMinutes : offsetMinutes;
    const char sign = negative ? '-' : '+';

    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d %c%02d%02d",
        localTm.tm_year + 1900, localTm.tm_mon + 1, localTm.tm_mday,
        localTm.tm_hour, localTm.tm_min, localTm.tm_sec,
        sign, absMinutes / 60, absMinutes % 60);
    return buffer;
}

std::string trim(const std::string& s)
{
    std::size_t begin = 0;
    std::size_t end = s.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(s[begin])))
    {
        begin++;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(s[end - 1])))
    {
        end--;
    }
    return s.substr(begin, end - begin);
}

} // namespace

BanEntry::BanEntry(const std::string& bannedUsername) : username(bannedUsername), bannedBy("(Unknown)"), reason("Banned by an operator.")
{
}

const std::string& BanEntry::getBannedUsername() const
{
    return username;
}

void BanEntry::setBanStartDate(const std::string& formattedDate)
{
    banStartDate = formattedDate.empty() ? std::to_string(nowMillis()) : formattedDate;
}

const std::string& BanEntry::getBanStartDate() const
{
    return banStartDate;
}

void BanEntry::setBannedBy(const std::string& s)
{
    bannedBy = s;
}

const std::string& BanEntry::getBannedBy() const
{
    return bannedBy;
}

void BanEntry::setBanEndDate(const std::string& formattedDate)
{
    banEndDate = formattedDate;
}

const std::string& BanEntry::getBanEndDate() const
{
    return banEndDate;
}

bool BanEntry::hasBanExpired() const
{
    if (banEndDate.empty())
    {
        return false;
    }
    const std::int64_t end = std::strtoll(banEndDate.c_str(), nullptr, 10);
    return end < nowMillis();
}

void BanEntry::setBanReason(const std::string& s)
{
    reason = s;
}

const std::string& BanEntry::getBanReason() const
{
    return reason;
}

std::string BanEntry::buildBanString() const
{
    std::ostringstream out;
    out << username;
    out << "|";
    out << formatMillis(banStartDate.empty() ? nowMillis() : std::strtoll(banStartDate.c_str(), nullptr, 10));
    out << "|";
    out << bannedBy;
    out << "|";
    out << (banEndDate.empty() ? "Forever" : formatMillis(std::strtoll(banEndDate.c_str(), nullptr, 10)));
    out << "|";
    out << reason;
    return out.str();
}

BanEntry* BanEntry::parse(const std::string& line)
{
    const std::string trimmed = trim(line);
    if (trimmed.size() < 2)
    {
        return nullptr;
    }

    std::vector<std::string> parts;
    std::string current;
    for (char c : trimmed)
    {
        if (c == '|')
        {
            parts.push_back(current);
            current.clear();
        }
        else
        {
            current += c;
        }
    }
    parts.push_back(current);

    BanEntry* entry = new BanEntry(trim(parts[0]));
    if (parts.size() > 1)
    {
        std::string millis;
        if (parseDate(trim(parts[1]), millis))
        {
            entry->banStartDate = millis;
        }
        // Java: parse failure keeps the default "now" start date.
    }
    if (parts.size() > 2)
    {
        entry->setBannedBy(trim(parts[2]));
    }
    if (parts.size() > 3)
    {
        const std::string endDate = trim(parts[3]);
        if (!endDate.empty() && endDate != "Forever")
        {
            std::string millis;
            if (parseDate(endDate, millis))
            {
                entry->banEndDate = millis;
            }
        }
    }
    if (parts.size() > 4)
    {
        entry->setBanReason(trim(parts[4]));
    }
    return entry;
}

std::string BanEntry::formatDate(const std::string& millisSinceEpoch)
{
    return formatMillis(std::strtoll(millisSinceEpoch.c_str(), nullptr, 10));
}

bool BanEntry::parseDate(const std::string& text, std::string& millisSinceEpochOut)
{
    // Accept the format buildBanString writes: "yyyy-MM-dd HH:mm:ss Z" where the
    // zone is "+HHMM" or "+HH:MM". sscanf falls short on the optional colon, so
    // split the zone off manually.
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    if (std::sscanf(text.c_str(), "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour,
            &minute, &second) == 6)
    {
        std::int64_t offsetMinutes = 0;
        const std::size_t space = text.rfind(' ');
        if (space != std::string::npos && space + 1 < text.size())
        {
            const std::string zone = text.substr(space + 1);
            if ((zone[0] == '+' || zone[0] == '-') && zone.size() >= 5)
            {
                std::string digits = zone.substr(1);
                digits.erase(std::remove(digits.begin(), digits.end(), ':'), digits.end());
                if (digits.size() >= 4)
                {
                    const int hours = std::atoi(digits.substr(0, 2).c_str());
                    const int minutes = std::atoi(digits.substr(2).c_str());
                    offsetMinutes = static_cast<std::int64_t>(hours * 60 + minutes);
                    if (zone[0] == '-')
                    {
                        offsetMinutes = -offsetMinutes;
                    }
                }
            }
        }

        std::tm tmValue = {};
        tmValue.tm_year = year - 1900;
        tmValue.tm_mon = month - 1;
        tmValue.tm_mday = day;
        tmValue.tm_hour = hour;
        tmValue.tm_min = minute;
        tmValue.tm_sec = second;
        const std::time_t local = std::mktime(&tmValue);
        if (local != static_cast<std::time_t>(-1))
        {
            // Text was written with its own zone offset; convert back to UTC.
            std::int64_t millis = static_cast<std::int64_t>(local) * 1000 - offsetMinutes * 60 * 1000;
            millisSinceEpochOut = std::to_string(millis);
            return true;
        }
    }

    // Fall back to a bare epoch value (also what we round-trip internally).
    char* end = nullptr;
    const std::int64_t value = std::strtoll(text.c_str(), &end, 10);
    if (!text.empty() && end != nullptr && *end == '\0')
    {
        millisSinceEpochOut = std::to_string(value);
        return true;
    }
    return false;
}

} // namespace RevisionEngine
