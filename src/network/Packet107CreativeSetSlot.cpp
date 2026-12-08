#include "network/Packet107CreativeSetSlot.h"

#include "item/ItemStack.h"
#include "network/NetHandler.h"

namespace RevisionEngine
{

Packet107CreativeSetSlot::Packet107CreativeSetSlot(int i, ItemStack* itemstack) : slot(i), itemStack(itemstack != nullptr ? ItemStack::copyItemStack(itemstack) : nullptr)
{
}

Packet107CreativeSetSlot::~Packet107CreativeSetSlot()
{
    delete itemStack;
}

void Packet107CreativeSetSlot::readPacketData(DataInputBuffer& datainputstream)
{
    slot = datainputstream.readShort();
    delete itemStack;
    itemStack = func_40187_b(datainputstream);
}

void Packet107CreativeSetSlot::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeShort(slot);
    writeItemStack(itemStack, dataoutputstream);
}

void Packet107CreativeSetSlot::processPacket(NetHandler* nethandler)
{
    nethandler->handleCreativeSetSlot(this);
}

int Packet107CreativeSetSlot::getPacketSize()
{
    return 8;
}

} // namespace RevisionEngine