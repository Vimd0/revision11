#include "entity/DataWatcher.h"

#include "world/ChunkCoordinates.h"
#include "item/ItemStack.h"

#include <stdexcept>
#include <variant>

namespace RevisionEngine
{

DataWatcher::DataWatcher() : objectChanged(false)
{
}

void DataWatcher::addObjectTyped(int objectType, int i, const WatchableValue& obj)
{
    if (i > 31)
    {
        throw std::invalid_argument("Data value id is too big with " + std::to_string(i) + "! (Max is 31)");
    }
    if (watchedObjects.find(i) != watchedObjects.end())
    {
        throw std::invalid_argument("Duplicate id value for " + std::to_string(i) + "!");
    }
    WatchableObject watchableobject(objectType, i, obj);
    watchedObjects.insert(std::make_pair(i, watchableobject));
}

void DataWatcher::addObject(int i, std::int8_t obj)
{
    addObjectTyped(0, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, std::int16_t obj)
{
    addObjectTyped(1, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, std::int32_t obj)
{
    addObjectTyped(2, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, float obj)
{
    addObjectTyped(3, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, const std::string& obj)
{
    addObjectTyped(4, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, ItemStack* obj)
{
    addObjectTyped(5, i, WatchableValue(obj));
}

void DataWatcher::addObject(int i, const ChunkCoordinates& obj)
{
    addObjectTyped(6, i, WatchableValue(obj));
}

std::int8_t DataWatcher::getWatchableObjectByte(int i)
{
    return std::get<std::int8_t>(watchedObjects.at(i).getObject());
}

std::int16_t DataWatcher::getWatchableObjectShort(int i)
{
    return std::get<std::int16_t>(watchedObjects.at(i).getObject());
}

std::int32_t DataWatcher::getWatchableObjectInt(int i)
{
    return std::get<std::int32_t>(watchedObjects.at(i).getObject());
}

std::string DataWatcher::getWatchableObjectString(int i)
{
    return std::get<std::string>(watchedObjects.at(i).getObject());
}

void DataWatcher::updateObjectTyped(int i, const WatchableValue& obj)
{
    WatchableObject& watchableobject = watchedObjects.at(i);
    if (!(obj == watchableobject.getObject()))
    {
        watchableobject.setObject(obj);
        watchableobject.setWatching(true);
        objectChanged = true;
    }
}

void DataWatcher::updateObject(int i, std::int8_t obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, std::int16_t obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, std::int32_t obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, float obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, const std::string& obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, ItemStack* obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateObject(int i, const ChunkCoordinates& obj)
{
    updateObjectTyped(i, WatchableValue(obj));
}

void DataWatcher::updateWatchedObjectsFromList(const std::vector<WatchableObject>& list)
{
    for (const WatchableObject& watchableobject : list)
    {
        std::map<int, WatchableObject>::iterator it = watchedObjects.find(watchableobject.getDataValueId());
        if (it != watchedObjects.end())
        {
            it->second.setObject(watchableobject.getObject());
        }
    }
}

} // namespace RevisionEngine
