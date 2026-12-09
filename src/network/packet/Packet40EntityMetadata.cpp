#include "network/packet/Packet40EntityMetadata.h"

#include "world/entity/DataWatcher.h"
#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet40EntityMetadata::Packet40EntityMetadata(int entityId, DataWatcher* dataWatcher) : metaData(dataWatcher)
{
    this->entityId = entityId;
}

void Packet40EntityMetadata::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    metadata = DataWatcher::readWatchableObjects(datainputstream);
}

void Packet40EntityMetadata::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    if (metaData != nullptr)
    {
        metaData->writeWatchableObjects(dataoutputstream);
    }
    else
    {
        DataWatcher::writeObjectsInListToStream(metadata, dataoutputstream);
    }
}

void Packet40EntityMetadata::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityMetadata(this);
}

int Packet40EntityMetadata::getPacketSize()
{
    return 5;
}

const std::vector<WatchableObject>& Packet40EntityMetadata::getMetadata() const
{
    return metadata;
}

} // namespace RevisionEngine