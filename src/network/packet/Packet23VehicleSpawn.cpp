#include "network/packet/Packet23VehicleSpawn.h"

#include "network/NetHandler.h"

namespace RevisionEngine
{

void Packet23VehicleSpawn::readPacketData(DataInputBuffer& datainputstream)
{
    entityId = datainputstream.readInt();
    type = datainputstream.readByte();
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readInt();
    zPosition = datainputstream.readInt();
    throwerEntityId = datainputstream.readInt();
    if (throwerEntityId > 0)
    {
        speedX = datainputstream.readShort();
        speedY = datainputstream.readShort();
        speedZ = datainputstream.readShort();
    }
}

void Packet23VehicleSpawn::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(entityId);
    dataoutputstream.writeByte(type);
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeInt(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeInt(throwerEntityId);
    if (throwerEntityId > 0)
    {
        dataoutputstream.writeShort(speedX);
        dataoutputstream.writeShort(speedY);
        dataoutputstream.writeShort(speedZ);
    }
}

void Packet23VehicleSpawn::processPacket(NetHandler* nethandler)
{
    nethandler->handleVehicleSpawn(this);
}

int Packet23VehicleSpawn::getPacketSize()
{
    return (21 + throwerEntityId) <= 0 ? 0 : 6;
}

} // namespace RevisionEngine