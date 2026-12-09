#include "network/packet/Packet16BlockItemSwitch.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet16BlockItemSwitch::Packet16BlockItemSwitch(int i) : id(i)
{
}

void Packet16BlockItemSwitch::readPacketData(DataInputBuffer& datainputstream)
{
    id = datainputstream.readShort();
}

void Packet16BlockItemSwitch::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeShort(id);
}

void Packet16BlockItemSwitch::processPacket(NetHandler* nethandler)
{
    nethandler->handleBlockItemSwitch(this);
}

int Packet16BlockItemSwitch::getPacketSize()
{
    return 2;
}

} // namespace RevisionEngine