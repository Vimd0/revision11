#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

class Packet61DoorChange : public Packet
{
public:
    Packet61DoorChange() = default;

    int getPacketId() const override
    {
        return 61;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int sfxID;
    int auxData;
    int posX;
    int posY;
    int posZ;
};

} // namespace RevisionEngine