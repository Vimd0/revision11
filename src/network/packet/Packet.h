#pragma once

#include "network/DataStream.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class ItemStack;
class NetHandler;

// Base class for every network packet.
class Packet
{
public:
    Packet();

    virtual ~Packet() = default;

    virtual int getPacketId() const = 0;
    virtual void readPacketData(DataInputBuffer& datainputstream) = 0;
    virtual void writePacketData(DataOutputBuffer& dataoutputstream) = 0;
    virtual void processPacket(NetHandler* nethandler) = 0;
    virtual int getPacketSize() = 0;

    static Packet* getNewPacket(int i);
    static Packet* readPacket(DataInputBuffer& datainputstream, bool flag);
    static void writePacket(Packet* packet, DataOutputBuffer& dataoutputstream);

    static void writeString(const std::string& s, DataOutputBuffer& dataoutputstream);
    static std::string readString(DataInputBuffer& datainputstream, int i);

    static bool isPacketAllowed(int i, bool serverHandler);

    static ItemStack* func_40187_b(DataInputBuffer& datainputstream);
    static void writeItemStack(ItemStack* itemstack, DataOutputBuffer& dataoutputstream);
    static nbt::NBTTagCompound* func_40186_c(DataInputBuffer& datainputstream);
    static void func_40189_a(nbt::NBTTagCompound* nbttagcompound, DataOutputBuffer& dataoutputstream);

    const long long creationTimeMillis;
    bool isChunkDataPacket;
};

} // namespace RevisionEngine