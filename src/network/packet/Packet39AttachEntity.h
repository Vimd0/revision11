#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

class Packet39AttachEntity : public Packet
{
public:
    Packet39AttachEntity() = default;

    int getPacketId() const override
    {
        return 39;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityId;
    int vehicleEntityId;
};

} // namespace RevisionEngine