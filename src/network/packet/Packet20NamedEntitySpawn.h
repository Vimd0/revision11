#pragma once

#include "network/packet/Packet.h"

#include <cstdint>
#include <string>

namespace RevisionEngine
{

class EntityPlayer;
class NetHandler;

// Network packet 20: spawn a named player entity.
class Packet20NamedEntitySpawn : public Packet
{
public:
    Packet20NamedEntitySpawn() = default;
    explicit Packet20NamedEntitySpawn(EntityPlayer* entityplayer);

    int getPacketId() const override
    {
        return 20;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    std::string name;
    int xPosition;
    int yPosition;
    int zPosition;
    std::int8_t rotation;
    std::int8_t pitch;
    int currentItem;
    std::int8_t playerNumber;
    std::int8_t skinId;
};

} // namespace RevisionEngine