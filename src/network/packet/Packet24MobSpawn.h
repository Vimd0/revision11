#pragma once

#include "world/entity/WatchableObject.h"
#include "network/packet/Packet.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

class DataWatcher;
class EntityLiving;
class NetHandler;
class WatchableObject;

// Network packet 24: spawn a mob entity.
class Packet24MobSpawn : public Packet
{
public:
    Packet24MobSpawn() = default;
    explicit Packet24MobSpawn(EntityLiving* entityliving);

    int getPacketId() const override
    {
        return 24;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    const std::vector<WatchableObject>& getMetadata() const;

    int entityId;
    int type;
    int xPosition;
    int yPosition;
    int zPosition;
    std::int8_t yaw;
    std::int8_t pitch;
    DataWatcher* metaData;
    std::vector<WatchableObject> receivedMetadata;
};

} // namespace RevisionEngine