#include "network/packet/Packet43Experience.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet43Experience::readPacketData(DataInputBuffer& datainputstream)
{
    experience = datainputstream.readFloat();
    experienceLevel = datainputstream.readShort();
    experienceTotal = datainputstream.readShort();
}

void Packet43Experience::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeFloat(experience);
    dataoutputstream.writeShort(experienceLevel);
    dataoutputstream.writeShort(experienceTotal);
}

void Packet43Experience::processPacket(NetHandler* nethandler)
{
    nethandler->handleExperience(this);
}

int Packet43Experience::getPacketSize()
{
    return 4;
}

} // namespace RevisionEngine