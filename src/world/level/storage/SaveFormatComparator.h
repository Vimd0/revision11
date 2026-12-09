#pragma once

#include <cstdint>
#include <string>

namespace RevisionEngine
{

// Sortable summary of one saved world for the world list.
class SaveFormatComparator
{
public:
    const std::string fileName;
    const std::string displayName;
    const std::int64_t lastTimePlayed;
    const std::int64_t sizeOnDisk;
    const bool requiresConversion_;
    const int gameType;
    const bool hardcore;
    const bool cheatsEnabled;

    SaveFormatComparator(const std::string& s, const std::string& s1, std::int64_t l, std::int64_t l1, int i, bool flag, bool flag1, bool flag2) : fileName(s), displayName(s1), lastTimePlayed(l), sizeOnDisk(l1), requiresConversion_(flag), gameType(i), hardcore(flag1), cheatsEnabled(flag2)
    {
    }

    std::string getFileName() const
    {
        return fileName;
    }

    std::string getDisplayName() const
    {
        return displayName;
    }

    bool requiresConversion() const
    {
        return requiresConversion_;
    }

    std::int64_t getLastTimePlayed() const
    {
        return lastTimePlayed;
    }

    int compareTo(const SaveFormatComparator& saveformatcomparator) const
    {
        if (lastTimePlayed < saveformatcomparator.lastTimePlayed)
        {
            return 1;
        }
        if (lastTimePlayed > saveformatcomparator.lastTimePlayed)
        {
            return -1;
        }
        return fileName.compare(saveformatcomparator.fileName);
    }

    int getGameType() const
    {
        return gameType;
    }

    bool isHardcoreModeEnabled() const
    {
        return hardcore;
    }

    bool getCheatsEnabled() const
    {
        return cheatsEnabled;
    }
};

} // namespace RevisionEngine
