#pragma once

#include "network/packet/Packet.h"

#include <vector>

namespace RevisionEngine
{

class NetHandler;

class Packet51MapChunk : public Packet
{
public:
    Packet51MapChunk();

    int getPacketId() const override
    {
        return 51;
    }

    void readPacketData(DataInputBuffer& datainputstream) override;
    void writePacketData(DataOutputBuffer& dataoutputstream) override;
    void processPacket(NetHandler* nethandler) override;
    int getPacketSize() override;

    int xPosition;
    int yPosition;
    int zPosition;
    int xSize;
    int ySize;
    int zSize;
    std::vector<std::uint8_t> chunk;
    int chunkSize;
    std::vector<std::uint8_t> biomes;
    int compressedSize;
};

} // namespace RevisionEngine