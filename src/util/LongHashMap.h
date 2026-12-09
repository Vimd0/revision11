#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>

#include "util/LongHashMapEntry.h"

namespace RevisionEngine
{

template <typename T>
// Chained hash map keyed by 64-bit values, with corruption guards.
class LongHashMap
{
public:
    LongHashMap() : hashArray(16, nullptr), numHashElements(0), capacity(12), modCount(0)
    {
    }

    ~LongHashMap()
    {
        for (std::size_t j = 0; j < hashArray.size(); j++)
        {
            LongHashMapEntry<T>* e = hashArray[j];
            while (e != nullptr)
            {
                LongHashMapEntry<T>* next = e->nextEntry;
                delete e;
                e = next;
            }
        }
    }

    LongHashMap(const LongHashMap&) = delete;
    LongHashMap& operator=(const LongHashMap&) = delete;

    int getNumHashElements()
    {
        return numHashElements;
    }

    T getValueByKey(std::int64_t l)
    {
        int i = getHashedKey(l);
        int count = 0;
        for (LongHashMapEntry<T>* e = hashArray[getHashIndex(i, static_cast<int>(hashArray.size()))]; e != nullptr; e = e->nextEntry)
        {
            if (++count > kMaxChainScan)
            {
                reportCorruption(i, l);
                return T{};
            }
            if (e->key == l)
            {
                return e->value;
            }
        }
        return T{};
    }

    bool containsKey(std::int64_t l)
    {
        return getEntry(l) != nullptr;
    }

    LongHashMapEntry<T>* getEntry(std::int64_t l)
    {
        int i = getHashedKey(l);
        int count = 0;
        for (LongHashMapEntry<T>* e = hashArray[getHashIndex(i, static_cast<int>(hashArray.size()))]; e != nullptr; e = e->nextEntry)
        {
            if (++count > kMaxChainScan)
            {
                reportCorruption(i, l);
                return nullptr;
            }
            if (e->key == l)
            {
                return e;
            }
        }
        return nullptr;
    }

    void add(std::int64_t l, T obj)
    {
        int i = getHashedKey(l);
        int j = getHashIndex(i, static_cast<int>(hashArray.size()));
        int count = 0;
        for (LongHashMapEntry<T>* e = hashArray[j]; e != nullptr; e = e->nextEntry)
        {
            if (++count > kMaxChainScan)
            {
                reportCorruption(i, l);
                break;
            }
            if (e->key == l)
            {
                e->value = obj;
                return;
            }
        }
        modCount++;
        createKey(i, l, obj, j);
    }

    T remove(std::int64_t l)
    {
        LongHashMapEntry<T>* e = removeKey(l);
        return e != nullptr ? e->value : T{};
    }

    LongHashMapEntry<T>* removeKey(std::int64_t l)
    {
        int i = getHashedKey(l);
        int j = getHashIndex(i, static_cast<int>(hashArray.size()));
        LongHashMapEntry<T>* e = hashArray[j];
        LongHashMapEntry<T>* e1;
        LongHashMapEntry<T>* e2;
        int count = 0;
        for (e1 = e; e1 != nullptr; e1 = e2)
        {
            if (++count > kMaxChainScan)
            {
                reportCorruption(i, l);
                return nullptr;
            }
            e2 = e1->nextEntry;
            if (e1->key == l)
            {
                modCount++;
                numHashElements--;
                if (e == e1)
                {
                    hashArray[j] = e2;
                }
                else
                {
                    e->nextEntry = e2;
                }
                return e1;
            }
            e = e1;
        }
        return e1;
    }

    static int getHashCode(std::int64_t l)
    {
        return getHashedKey(l);
    }

private:
    static constexpr int kMaxChainScan = 1 << 17;

    std::vector<LongHashMapEntry<T>*> hashArray;
    int numHashElements;
    int capacity;
    float percent = 0.75f;
    int modCount;

    static void reportCorruption(int bucket, std::int64_t l)
    {
        std::fprintf(stderr, "LongHashMap: bucket chain scan exceeded %d entries (bucket=%d key=%lld); " "map may be corrupted\n", kMaxChainScan, bucket, static_cast<long long>(l));
    }

    static int getHashedKey(std::int64_t l)
    {
        return hash(static_cast<int>(static_cast<std::uint64_t>(l) ^ (static_cast<std::uint64_t>(l) >> 32)));
    }

    static int hash(int i)
    {
        std::uint32_t v = static_cast<std::uint32_t>(i);
        v ^= (v >> 20) ^ (v >> 12);
        v = v ^ (v >> 7) ^ (v >> 4);
        return static_cast<int>(v);
    }

    static int getHashIndex(int i, int j)
    {
        return i & (j - 1);
    }

    void resizeTable(int i)
    {
        const std::vector<LongHashMapEntry<T>*>& alonghashmapentry = hashArray;
        int j = static_cast<int>(alonghashmapentry.size());
        if (j == 0x40000000)
        {
            capacity = 0x7fffffff;
            return;
        }
        std::vector<LongHashMapEntry<T>*> alonghashmapentry1(static_cast<std::size_t>(i), nullptr);
        copyHashTableTo(alonghashmapentry1);
        hashArray = std::move(alonghashmapentry1);
        capacity = static_cast<int>(static_cast<float>(i) * percent);
    }

    void copyHashTableTo(std::vector<LongHashMapEntry<T>*>& alonghashmapentry)
    {
        int i = static_cast<int>(alonghashmapentry.size());
        for (int j = 0; j < static_cast<int>(hashArray.size()); j++)
        {
            LongHashMapEntry<T>* e = hashArray[j];
            if (e == nullptr)
            {
                continue;
            }
            hashArray[j] = nullptr;
            do
            {
                LongHashMapEntry<T>* e1 = e->nextEntry;
                int k = getHashIndex(e->field_35831_d, i);
                e->nextEntry = alonghashmapentry[k];
                alonghashmapentry[k] = e;
                e = e1;
            } while (e != nullptr);
        }
    }

    void createKey(int i, std::int64_t l, T obj, int j)
    {
        ++sRehashDepth;
        LongHashMapEntry<T>* e = hashArray[j];
        hashArray[j] = new LongHashMapEntry<T>(i, l, obj, e);
        if (numHashElements++ >= capacity)
        {
            if (sRehashDepth == 1)
            {
                resizeTable(2 * static_cast<int>(hashArray.size()));
            }
        }
        --sRehashDepth;
    }

    inline static thread_local int sRehashDepth = 0;
};

} // namespace RevisionEngine
