#include "world/entity/DataWatcher.h"

#include "world/level/chunk/ChunkCoordinates.h"
#include "world/item/ItemStack.h"
#include "network/packet/Packet.h"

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

ItemStack* DataWatcher::getWatchableObjectItemStack(int i)
{
    return std::get<ItemStack*>(watchedObjects.at(i).getObject());
}

void DataWatcher::setObjectWatched(int i)
{
    watchedObjects.at(i).setWatching(true);
    objectChanged = true;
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

void DataWatcher::writeWatchableObjects(DataOutputBuffer& dataoutputstream) const
{
    for (const auto& pair : watchedObjects)
    {
        writeWatchableObject(dataoutputstream, pair.second);
    }
    dataoutputstream.writeByte(127);
}

void DataWatcher::writeObjectsInListToStream(const std::vector<WatchableObject>& list, DataOutputBuffer& dataoutputstream)
{
    for (const WatchableObject& watchableobject : list)
    {
        writeWatchableObject(dataoutputstream, watchableobject);
    }
    dataoutputstream.writeByte(127);
}

void DataWatcher::writeWatchableObject(DataOutputBuffer& dataoutputstream, const WatchableObject& watchableobject)
{
    const int i = (watchableobject.getObjectType() << 5 | watchableobject.getDataValueId() & 0x1f) & 0xff;
    dataoutputstream.writeByte(i);
    switch (watchableobject.getObjectType())
    {
    case 0:
        dataoutputstream.writeByte(std::get<std::int8_t>(watchableobject.getObject()));
        break;
    case 1:
        dataoutputstream.writeShort(std::get<std::int16_t>(watchableobject.getObject()));
        break;
    case 2:
        dataoutputstream.writeInt(std::get<std::int32_t>(watchableobject.getObject()));
        break;
    case 3:
        dataoutputstream.writeFloat(std::get<float>(watchableobject.getObject()));
        break;
    case 4:
        Packet::writeString(std::get<std::string>(watchableobject.getObject()), dataoutputstream);
        break;
    case 5:
        Packet::writeItemStack(std::get<ItemStack*>(watchableobject.getObject()), dataoutputstream);
        break;
    case 6:
        {
            const ChunkCoordinates& chunkcoordinates = std::get<ChunkCoordinates>(watchableobject.getObject());
            dataoutputstream.writeInt(chunkcoordinates.posX);
            dataoutputstream.writeInt(chunkcoordinates.posY);
            dataoutputstream.writeInt(chunkcoordinates.posZ);
            break;
        }
    default:
        break;
    }
}

std::vector<WatchableObject> DataWatcher::readWatchableObjects(DataInputBuffer& datainputstream)
{
    std::vector<WatchableObject> arraylist;
    int byte0 = datainputstream.readByte();
    while (byte0 != 127)
    {
        const int i = (byte0 & 0xe0) >> 5;
        const int j = byte0 & 0x1f;
        WatchableValue obj;
        switch (i)
        {
        case 0:
            obj = static_cast<std::int8_t>(datainputstream.readByte());
            break;
        case 1:
            obj = static_cast<std::int16_t>(datainputstream.readShort());
            break;
        case 2:
            obj = datainputstream.readInt();
            break;
        case 3:
            obj = datainputstream.readFloat();
            break;
        case 4:
            obj = Packet::readString(datainputstream, 64);
            break;
        case 5:
            obj = Packet::func_40187_b(datainputstream);
            break;
        case 6:
            {
                const int k = datainputstream.readInt();
                const int l = datainputstream.readInt();
                const int i1 = datainputstream.readInt();
                obj = ChunkCoordinates(k, l, i1);
                break;
            }
        default:
            break;
        }
        arraylist.push_back(WatchableObject(i, j, obj));
        byte0 = datainputstream.readByte();
    }
    return arraylist;
}

} // namespace RevisionEngine
