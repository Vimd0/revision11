#include "world/level/NextTickListEntry.h"

namespace RevisionEngine
{

std::int64_t NextTickListEntry::nextTickEntryID = 0L;

NextTickListEntry::NextTickListEntry(int i, int j, int k, int l) : xCoord(i), yCoord(j), zCoord(k), blockID(l), scheduledTime(0), tickEntryID(nextTickEntryID++)
{
}

bool NextTickListEntry::equals(const NextTickListEntry& obj) const
{
    return xCoord == obj.xCoord && yCoord == obj.yCoord && zCoord == obj.zCoord && blockID == obj.blockID;
}

int NextTickListEntry::hashCode() const
{
    return (xCoord * 1024 * 1024 + zCoord * 1024 + yCoord) * 256 + blockID;
}

NextTickListEntry* NextTickListEntry::setScheduledTime(std::int64_t l)
{
    scheduledTime = l;
    return this;
}

int NextTickListEntry::comparer(const NextTickListEntry& obj) const
{
    if (scheduledTime < obj.scheduledTime)
    {
        return -1;
    }
    if (scheduledTime > obj.scheduledTime)
    {
        return 1;
    }
    if (tickEntryID < obj.tickEntryID)
    {
        return -1;
    }
    return tickEntryID <= obj.tickEntryID ? 0 : 1;
}

} // namespace RevisionEngine
