#include "network/packet/Packet70Bed.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

const char* Packet70Bed::bedChat[4] = { "tile.bed.notValid", nullptr, nullptr, "gameMode.changed" };

void Packet70Bed::readPacketData(DataInputBuffer& datainputstream)
{
    bedState = datainputstream.readByteOrEof();
    gameMode = datainputstream.readByteOrEof();
}

void Packet70Bed::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeByte(bedState);
    dataoutputstream.writeByte(gameMode);
}

void Packet70Bed::processPacket(NetHandler* nethandler)
{
    nethandler->handleBed(this);
}

int Packet70Bed::getPacketSize()
{
    return 2;
}

} // namespace RevisionEngine