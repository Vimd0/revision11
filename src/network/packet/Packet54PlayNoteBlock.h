#pragma once

#include "network/packet/Packet.h"

namespace RevisionEngine
{

class NetHandler;

// Network packet 54: play a note block sound.
class Packet54PlayNoteBlock : public Packet
{
public:
    Packet54PlayNoteBlock() = default;

    int getPacketId() const override
    {
        return 54;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xLocation;
    int yLocation;
    int zLocation;
    int instrumentType;
    int pitch;
};

} // namespace RevisionEngine