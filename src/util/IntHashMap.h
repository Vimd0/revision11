#pragma once

#include <unordered_map>
#include <unordered_set>

namespace RevisionEngine::util
{

template <typename T>
// Unordered map from int keys to values that keeps a key set.
class IntHashMap
{
public:
    T lookup(int key) const
    {
        const auto it = slots.find(key);
        return it != slots.end() ? it->second : T{};
    }

    bool containsKey(int key) const
    {
        return slots.find(key) != slots.end();
    }

    void addKey(int key, T value)
    {
        keySet.insert(key);
        slots[key] = value;
    }

    T removeObject(int key)
    {
        keySet.erase(key);
        const auto it = slots.find(key);
        if (it == slots.end())
        {
            return T{};
        }
        T value = it->second;
        slots.erase(it);
        return value;
    }

    void clearMap()
    {
        slots.clear();
        keySet.clear();
    }

    const std::unordered_set<int>& getKeySet() const
    {
        return keySet;
    }

private:
    std::unordered_map<int, T> slots;
    std::unordered_set<int> keySet;
};

} // namespace RevisionEngine::util
