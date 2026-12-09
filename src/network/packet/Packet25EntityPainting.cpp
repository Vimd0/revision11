#include "network/packet/Packet25EntityPainting.h"

#include "network/NetHandler.h"
#include "client/renderer/entity/EnumArt.h"

namespace RevisionEngine
{

void Packet25EntityPainting::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    title = readString(datainputstream, enumArtMaxTitleLength());
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    direction = datainputstream.readInt();
}

void Packet25EntityPainting::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    writeString(title, dataoutputstream);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeInt(direction);
}

void Packet25EntityPainting::processPacket(NetHandler* nethandler)
{
    nethandler->handleEntityPainting(this);
}

int Packet25EntityPainting::getPacketSize()
{
    return 24;
}

} // namespace RevisionEngine