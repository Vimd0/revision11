#pragma once

#include "entity/WatchableObject.h"

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class ChunkCoordinates;
class ItemStack;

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

    void updateObject(int i, std::int8_t obj);
    void updateObject(int i, std::int16_t obj);
    void updateObject(int i, std::int32_t obj);
    void updateObject(int i, float obj);
    void updateObject(int i, const std::string& obj);
    void updateObject(int i, ItemStack* obj);
    void updateObject(int i, const ChunkCoordinates& obj);

    void updateWatchedObjectsFromList(const std::vector<WatchableObject>& list);

private:
    void addObjectTyped(int objectType, int i, const WatchableValue& obj);
    void updateObjectTyped(int i, const WatchableValue& obj);

    std::map<int, WatchableObject> watchedObjects;
    bool objectChanged;
};

} // namespace RevisionEngine
