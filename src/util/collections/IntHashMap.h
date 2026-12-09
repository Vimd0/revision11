#pragma once

#include <cstddef>
#include <set>
#include <vector>

#include "util/collections/IntHashMapEntry.h"

namespace RevisionEngine
{

template <typename T>
// Chained hash map from int keys to values.
class IntHashMap
{
public:
    IntHashMap() : slots(16, nullptr), numHashElements(0), threshold(12), versionStamp(0)
    {
    }

    ~IntHashMap()
    {
        for (std::size_t i = 0; i < slots.size(); i++)
        {
            IntHashMapEntry<T>* entry = slots[i];
            while (entry != nullptr)
            {
                IntHashMapEntry<T>* next = entry->nextEntry;
                delete entry;
                entry = next;
            }
        }
    }

    IntHashMap(const IntHashMap&) = delete;
    IntHashMap& operator=(const IntHashMap&) = delete;

    T lookup(int i)
    {
        int j = computeHash(i);
        for (IntHashMapEntry<T>* inthashmapentry = slots[getSlotIndex(j, static_cast<int>(slots.size()))]; inthashmapentry != nullptr; inthashmapentry = inthashmapentry->nextEntry)
        {
            if (inthashmapentry->hashEntry == i)
            {
                return inthashmapentry->valueEntry;
            }
        }
        return T{};
    }

    bool containsKey(int i)
    {
        return lookupEntry(i) != nullptr;
    }

    IntHashMapEntry<T>* lookupEntry(int i)
    {
        int j = computeHash(i);
        for (IntHashMapEntry<T>* inthashmapentry = slots[getSlotIndex(j, static_cast<int>(slots.size()))]; inthashmapentry != nullptr; inthashmapentry = inthashmapentry->nextEntry)
        {
            if (inthashmapentry->hashEntry == i)
            {
                return inthashmapentry;
            }
        }
        return nullptr;
    }

    void addKey(int i, T obj)
    {
        keySet.insert(i);
        int j = computeHash(i);
        int k = getSlotIndex(j, static_cast<int>(slots.size()));
        for (IntHashMapEntry<T>* inthashmapentry = slots[k]; inthashmapentry != nullptr; inthashmapentry = inthashmapentry->nextEntry)
        {
            if (inthashmapentry->hashEntry == i)
            {
                inthashmapentry->valueEntry = obj;
            }
        }
        versionStamp++;
        insert(j, i, obj, k);
    }

    T removeObject(int i)
    {
        keySet.erase(i);
        IntHashMapEntry<T>* inthashmapentry = removeEntry(i);
        return inthashmapentry != nullptr ? inthashmapentry->valueEntry : T{};
    }

    IntHashMapEntry<T>* removeEntry(int i)
    {
        int j = computeHash(i);
        int k = getSlotIndex(j, static_cast<int>(slots.size()));
        IntHashMapEntry<T>* inthashmapentry = slots[k];
        IntHashMapEntry<T>* inthashmapentry1;
        IntHashMapEntry<T>* inthashmapentry2;
        for (inthashmapentry1 = inthashmapentry; inthashmapentry1 != nullptr; inthashmapentry1 = inthashmapentry2)
        {
            inthashmapentry2 = inthashmapentry1->nextEntry;
            if (inthashmapentry1->hashEntry == i)
            {
                versionStamp++;
                numHashElements--;
                if (inthashmapentry == inthashmapentry1)
                {
                    slots[k] = inthashmapentry2;
                }
                else
                {
                    inthashmapentry->nextEntry = inthashmapentry2;
                }
                return inthashmapentry1;
            }
            inthashmapentry = inthashmapentry1;
        }
        return inthashmapentry1;
    }

    void clearMap()
    {
        versionStamp++;
        for (std::size_t i = 0; i < slots.size(); i++)
        {
            slots[i] = nullptr;
        }
        numHashElements = 0;
    }

    std::set<int>& getKeySet()
    {
        return keySet;
    }

    static int getHash(int i)
    {
        return computeHash(i);
    }

private:
    std::vector<IntHashMapEntry<T>*> slots;
    int numHashElements;
    int threshold;
    const float growFactor = 0.75f;
    int versionStamp;
    std::set<int> keySet;

    static int computeHash(int i)
    {
        i ^= i >> 20 ^ i >> 12;
        return i ^ i >> 7 ^ i >> 4;
    }

    static int getSlotIndex(int i, int j)
    {
        return i & j - 1;
    }

    void grow(int i)
    {
        std::vector<IntHashMapEntry<T>*> ainthashmapentry = slots;
        int j = static_cast<int>(ainthashmapentry.size());
        if (j == 0x40000000)
        {
            threshold = 0x7fffffff;
            return;
        }
        std::vector<IntHashMapEntry<T>*> ainthashmapentry1(static_cast<std::size_t>(i), nullptr);
        copyTo(ainthashmapentry1);
        slots = std::move(ainthashmapentry1);
        threshold = static_cast<int>(static_cast<float>(i) * growFactor);
    }

    void copyTo(std::vector<IntHashMapEntry<T>*>& ainthashmapentry)
    {
        std::vector<IntHashMapEntry<T>*> ainthashmapentry1 = slots;
        int i = static_cast<int>(ainthashmapentry.size());
        for (int j = 0; j < static_cast<int>(ainthashmapentry1.size()); j++)
        {
            IntHashMapEntry<T>* inthashmapentry = ainthashmapentry1[j];
            if (inthashmapentry == nullptr)
            {
                continue;
            }
            ainthashmapentry1[j] = nullptr;
            do
            {
                IntHashMapEntry<T>* inthashmapentry1 = inthashmapentry->nextEntry;
                int k = getSlotIndex(inthashmapentry->slotHash, i);
                inthashmapentry->nextEntry = ainthashmapentry[k];
                ainthashmapentry[k] = inthashmapentry;
                inthashmapentry = inthashmapentry1;
            } while (inthashmapentry != nullptr);
        }
    }

    void insert(int i, int j, T obj, int k)
    {
        IntHashMapEntry<T>* inthashmapentry = slots[k];
        slots[k] = new IntHashMapEntry<T>(i, j, obj, inthashmapentry);
        if (numHashElements++ >= threshold)
        {
            grow(2 * static_cast<int>(slots.size()));
        }
    }
};

} // namespace RevisionEngine
