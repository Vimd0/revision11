#include "network/packet/Packet60Explosion.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet60Explosion::readPacketData(DataInputBuffer& datainputstream)
{
    explosionX = datainputstream.readDouble();
    explosionY = datainputstream.readDouble();
    explosionZ = datainputstream.readDouble();
    explosionSize = datainputstream.readFloat();
    int i = datainputstream.readInt();
    destroyedBlockPositions.clear();
    destroyedBlockPositions.reserve(static_cast<std::size_t>(i));
    const int j = static_cast<int>(explosionX);
    const int k = static_cast<int>(explosionY);
    const int l = static_cast<int>(explosionZ);
    for (int i1 = 0; i1 < i; i1++)
    {
        const int j1 = datainputstream.readByteOrEof() + j;
        const int k1 = datainputstream.readByteOrEof() + k;
        const int l1 = datainputstream.readByteOrEof() + l;
        destroyedBlockPositions.push_back({j1, k1, l1});
    }
}

void Packet60Explosion::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeDouble(explosionX);
    dataoutputstream.writeDouble(explosionY);
    dataoutputstream.writeDouble(explosionZ);
    dataoutputstream.writeFloat(explosionSize);
    dataoutputstream.writeInt(static_cast<int>(destroyedBlockPositions.size()));
    const int i = static_cast<int>(explosionX);
    const int j = static_cast<int>(explosionY);
    const int k = static_cast<int>(explosionZ);
    for (const auto& position : destroyedBlockPositions)
    {
        dataoutputstream.writeByte(position[0] - i);
        dataoutputstream.writeByte(position[1] - j);
        dataoutputstream.writeByte(position[2] - k);
    }
}

void Packet60Explosion::processPacket(NetHandler* nethandler)
{
    nethandler->handleExplosion(this);
}

int Packet60Explosion::getPacketSize()
{
    return 32 + static_cast<int>(destroyedBlockPositions.size()) * 3;
}

} // namespace RevisionEngine