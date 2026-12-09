#include "network/packet/Packet61DoorChange.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet61DoorChange::readPacketData(DataInputBuffer& datainputstream)
{
    sfxID = datainputstream.readInt();
    posX = datainputstream.readInt();
    posY = datainputstream.readByteOrEof();
    posZ = datainputstream.readInt();
    auxData = datainputstream.readInt();
}

void Packet61DoorChange::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(sfxID);
    dataoutputstream.writeInt(posX);
    dataoutputstream.writeByte(posY);
    dataoutputstream.writeInt(posZ);
    dataoutputstream.writeInt(auxData);
}

void Packet61DoorChange::processPacket(NetHandler* nethandler)
{
    nethandler->handleDoorChange(this);
}

int Packet61DoorChange::getPacketSize()
{
    return 20;
}

} // namespace RevisionEngine