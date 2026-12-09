#pragma once

#include "world/entity/WatchableObject.h"
#include "network/DataStream.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class ChunkCoordinates;
class ItemStack;

// Entity data slots that stay in sync with clients.
class DataWatcher
{
public:
    DataWatcher();

    void addObject(int i, std::int8_t obj);
    void addObject(int i, std::int16_t obj);
    void addObject(int i, std::int32_t obj);
    void addObject(int i, float obj);
    void addObject(int i, const std::string& obj);
    void addObject(int i, ItemStack* obj);
    void addObject(int i, const ChunkCoordinates& obj);

    std::int8_t getWatchableObjectByte(int i);
    std::int16_t getWatchableObjectShort(int i);
    std::int32_t getWatchableObjectInt(int i);
    std::string getWatchableObjectString(int i);
    ItemStack* getWatchableObjectItemStack(int i);

    void updateObject(int i, std::int8_t obj);
    void updateObject(int i, std::int16_t obj);
    void updateObject(int i, std::int32_t obj);
    void updateObject(int i, float obj);
    void updateObject(int i, const std::string& obj);
    void updateObject(int i, ItemStack* obj);
    void updateObject(int i, const ChunkCoordinates& obj);
    void setObjectWatched(int i);

    void updateWatchedObjectsFromList(const std::vector<WatchableObject>& list);

    void writeWatchableObjects(DataOutputBuffer& dataoutputstream) const;
    static void writeObjectsInListToStream(const std::vector<WatchableObject>& list, DataOutputBuffer& dataoutputstream);
    static std::vector<WatchableObject> readWatchableObjects(DataInputBuffer& datainputstream);

private:
    static void writeWatchableObject(DataOutputBuffer& dataoutputstream, const WatchableObject& watchableobject);
    void addObjectTyped(int objectType, int i, const WatchableValue& obj);
    void updateObjectTyped(int i, const WatchableValue& obj);

    std::map<int, WatchableObject> watchedObjects;
    bool objectChanged;
};

} // namespace RevisionEngine
