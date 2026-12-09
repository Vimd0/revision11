#pragma once

#include "world/level/chunk/ChunkCoordinates.h"

#include <cstdint>
#include <string>
#include <variant>

namespace RevisionEngine
{

class ItemStack;

typedef std::variant<std::int8_t, std::int16_t, std::int32_t, float, std::string, ItemStack*, ChunkCoordinates> WatchableValue;

// One typed value stored in a DataWatcher slot.
class WatchableObject
{
public:
    WatchableObject(int i, int j, const WatchableValue& obj) : objectType(i), dataValueId(j), watchedObject(obj), isWatching(true)
    {
    }

    int getDataValueId() const
    {
        return dataValueId;
    }

    void setObject(const WatchableValue& obj)
    {
        watchedObject = obj;
    }

    const WatchableValue& getObject() const
    {
        return watchedObject;
    }

    int getObjectType() const
    {
        return objectType;
    }

    void setWatching(bool flag)
    {
        isWatching = flag;
    }

private:
    const int objectType;
    const int dataValueId;
    WatchableValue watchedObject;
    bool isWatching;
};

} // namespace RevisionEngine
