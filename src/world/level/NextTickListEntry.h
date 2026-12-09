#pragma once

#include <cstdint>

namespace RevisionEngine
{

// Scheduled block update with a due time.
class NextTickListEntry
{
public:
    int xCoord;
    int yCoord;
    int zCoord;
    int blockID;
    std::int64_t scheduledTime;

    NextTickListEntry(int i, int j, int k, int l);

    bool equals(const NextTickListEntry& obj) const;
    int hashCode() const;
    NextTickListEntry* setScheduledTime(std::int64_t l);
    int comparer(const NextTickListEntry& obj) const;

private:
    static std::int64_t nextTickEntryID;

    std::int64_t tickEntryID;
};

} // namespace RevisionEngine
