#pragma once

#include "world/entity/WatchableObject.h"
#include "network/packet/Packet.h"

#include <vector>

namespace RevisionEngine
{

class NetHandler;
class DataWatcher;

// Network packet 40: entity metadata values.
class Packet40EntityMetadata : public Packet
{
public:
    Packet40EntityMetadata() = default;
    Packet40EntityMetadata(int entityId, DataWatcher* dataWatcher);

    int getPacketId() const override
    {
        return 40;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    const std::vector<WatchableObject>& getMetadata() const;

    int entityId;
    std::vector<WatchableObject> metadata;
    DataWatcher* metaData = nullptr;
};

} // namespace RevisionEngine