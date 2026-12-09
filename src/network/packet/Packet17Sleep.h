#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 17: enter or leave a bed.
class Packet17Sleep : public Packet
{
public:
    Packet17Sleep() = default;

    int getPacketId() const override
    {
        return 17;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int entityID;
    int bedX;
    int bedY;
    int bedZ;
    int field_22046_e;
};

} // namespace RevisionEngine