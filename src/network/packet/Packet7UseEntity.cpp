#include "network/packet/Packet7UseEntity.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet7UseEntity::Packet7UseEntity(int i, int j, int k) : playerEntityId(i), targetEntity(j), isLeftClick(k)
{
}

void Packet7UseEntity::readPacketData(DataInputBuffer& datainputstream)
{
    playerEntityId = datainputstream.readInt();
    targetEntity = datainputstream.readInt();
    isLeftClick = datainputstream.readByte();
}

void Packet7UseEntity::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(playerEntityId);
    dataoutputstream.writeInt(targetEntity);
    dataoutputstream.writeByte(isLeftClick);
}

void Packet7UseEntity::processPacket(NetHandler* nethandler)
{
    nethandler->handleUseEntity(this);
}

int Packet7UseEntity::getPacketSize()
{
    return 9;
}

} // namespace RevisionEngine