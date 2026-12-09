#include "network/packet/Packet71Weather.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet71Weather::readPacketData(DataInputBuffer& datainputstream)
{
    entityID = datainputstream.readInt();
    isLightningBolt = datainputstream.readByteOrEof();
    posX = datainputstream.readInt();
    posY = datainputstream.readInt();
    posZ = datainputstream.readInt();
}

void Packet71Weather::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityID);
    dataoutputstream.writeByte(isLightningBolt);
    dataoutputstream.writeInt(posX);
    dataoutputstream.writeInt(posY);
    dataoutputstream.writeInt(posZ);
}

void Packet71Weather::processPacket(NetHandler* nethandler)
{
    nethandler->handleWeather(this);
}

int Packet71Weather::getPacketSize()
{
    return 17;
}

} // namespace RevisionEngine