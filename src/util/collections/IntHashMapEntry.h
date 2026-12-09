#pragma once

#include <sstream>
#include <string>

namespace RevisionEngine
{

template <typename T>
class IntHashMap;

template <typename T>
// One key/value entry in an IntHashMap bucket chain.
class IntHashMapEntry
{
public:
    const int hashEntry;
    T valueEntry;
    IntHashMapEntry<T>* nextEntry;
    const int slotHash;

    IntHashMapEntry(int i, int j, T obj, IntHashMapEntry<T>* inthashmapentry) : valueEntry(obj), nextEntry(inthashmapentry), hashEntry(j), slotHash(i)
    {
    }

    int getHash() const
    {
        return hashEntry;
    }

    T getValue() const
    {
        return valueEntry;
    }

    bool equals(const IntHashMapEntry<T>& obj) const
    {
        if (getHash() == obj.getHash())
        {
            if (getValue() == obj.getValue())
            {
                return true;
            }
        }
        return false;
    }

    int hashCode() const
    {
        return IntHashMap<T>::getHash(hashEntry);
    }

    std::string toString() const
    {
        std::ostringstream ss;
        ss << getHash() << "=" << getValue();
        return ss.str();
    }
};

} // namespace RevisionEngine
