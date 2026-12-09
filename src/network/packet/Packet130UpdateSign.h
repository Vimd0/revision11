#pragma once

#include "network/packet/Packet.h"

#include <array>
#include <string>

namespace RevisionEngine
{

class NetHandler;

// Network packet 130: update the text on a sign.
class Packet130UpdateSign : public Packet
{
public:
    Packet130UpdateSign();
    Packet130UpdateSign(int i, int j, int k, const std::array<std::string, 4>& as);

    int getPacketId() const override
    {
        return 130;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
    std::array<std::string, 4> signLines;
};

} // namespace RevisionEngine