#pragma once

#include <cstdint>
#include <sstream>
#include <string>

namespace RevisionEngine
{

template <typename T>
class LongHashMap;

template <typename T>
// One key/value entry in a LongHashMap bucket chain.
class LongHashMapEntry
{
public:
    const std::int64_t key;
    T value;
    LongHashMapEntry<T>* nextEntry;
    const int field_35831_d;

    LongHashMapEntry(int i, std::int64_t l, T obj, LongHashMapEntry<T>* longhashmapentry) : key(l), value(obj), nextEntry(longhashmapentry), field_35831_d(i)
    {
}

    std::int64_t func_35830_a() const
    {
        return key;
    }

    T func_35829_b() const
    {
        return value;
    }

    bool equals(const LongHashMapEntry<T>& obj) const
    {
        if (key == obj.key)
        {
            if (value == obj.value)
            {
                return true;
            }
        }
        return false;
    }

    int hashCode() const
    {
        return LongHashMap<T>::getHashCode(key);
    }

    std::string toString() const
    {
        std::ostringstream ss;
        ss << func_35830_a() << "=" << func_35829_b();
        return ss.str();
    }
};

} // namespace RevisionEngine
