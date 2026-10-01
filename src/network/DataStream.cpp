#include "network/DataStream.h"

#include <chrono>
#include <cstring>

namespace RevisionEngine
{

DataInputBuffer::DataInputBuffer(const std::uint8_t* data, std::size_t size) : data(data), size(size), pos(0)
{
}

DataInputBuffer::DataInputBuffer(const std::vector<std::uint8_t>& data) : data(data.data()), size(data.size()), pos(0)
{
}

DataInputBuffer::DataInputBuffer(ReadSource source) : data(nullptr), size(0), pos(0), source(std::move(source))
{
}

std::size_t DataInputBuffer::remaining() const
{
    return size - pos;
}

std::size_t DataInputBuffer::position() const
{
    return pos;
}

void DataInputBuffer::refill(std::size_t need)
{
    if (!source)
    {
        return;
    }
    std::vector<std::uint8_t> buffer(remaining() + 8192);
    std::memcpy(buffer.data(), data + pos, remaining());
    std::size_t total = remaining();
    pos = 0;
    do
    {
        if (total >= buffer.size())
        {
            buffer.resize(buffer.size() + 8192);
        }
        const std::size_t got = source(buffer.data() + total, buffer.size() - total);
        if (got == 0)
        {
            break;
        }
        total += got;
    }
    while (total < need);
    owned = std::move(buffer);
    owned.resize(total);
    data = owned.data();
    size = total;
}

void DataInputBuffer::require(std::size_t length)
{
    if (length > remaining() && source)
    {
        refill(length);
    }
    if (length > remaining())
    {
        throw EndOfStreamError("Reached end of stream");
    }
}

int DataInputBuffer::readByteOrEof()
{
    if (remaining() == 0 && source)
    {
        refill(1);
    }
    if (remaining() == 0)
    {
        return -1;
    }
    return static_cast<int>(data[pos++]);
}

int DataInputBuffer::readUnsignedByte()
{
    require(1);
    return static_cast<int>(data[pos++]);
}

int DataInputBuffer::readByte()
{
    return static_cast<std::int8_t>(readUnsignedByte());
}

int DataInputBuffer::readUnsignedShort()
{
    require(2);
    const int value = (static_cast<int>(data[pos]) << 8) | static_cast<int>(data[pos + 1]);
    pos += 2;
    return value;
}

int DataInputBuffer::readShort()
{
    return static_cast<std::int16_t>(readUnsignedShort());
}

int DataInputBuffer::readInt()
{
    require(4);
    const int value = (static_cast<int>(data[pos]) << 24) | (static_cast<int>(data[pos + 1]) << 16) | (static_cast<int>(data[pos + 2]) << 8) | static_cast<int>(data[pos + 3]);
    pos += 4;
    return value;
}

std::int64_t DataInputBuffer::readLong()
{
    require(8);
    std::uint64_t bits = 0;
    for (int i = 0; i < 8; ++i)
    {
        bits = (bits << 8) | static_cast<std::uint64_t>(data[pos + i]);
    }
    pos += 8;
    return static_cast<std::int64_t>(bits);
}

float DataInputBuffer::readFloat()
{
    std::uint32_t bits = static_cast<std::uint32_t>(readInt());
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

double DataInputBuffer::readDouble()
{
    std::uint64_t bits = static_cast<std::uint64_t>(readLong());
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::uint16_t DataInputBuffer::readChar()
{
    return static_cast<std::uint16_t>(readUnsignedShort());
}

bool DataInputBuffer::readBoolean()
{
    return readUnsignedByte() != 0;
}

void DataInputBuffer::readFully(std::uint8_t* buffer, std::size_t length)
{
    require(length);
    std::memcpy(buffer, data + pos, length);
    pos += length;
}

std::vector<std::uint8_t> DataInputBuffer::readBytes(std::size_t length)
{
    require(length);
    std::vector<std::uint8_t> result(data + pos, data + pos + length);
    pos += length;
    return result;
}

DataOutputBuffer::DataOutputBuffer()
{
}

void DataOutputBuffer::writeByte(int value)
{
    data.push_back(static_cast<std::uint8_t>(value));
}

void DataOutputBuffer::writeShort(int value)
{
    data.push_back(static_cast<std::uint8_t>((value >> 8) & 0xff));
    data.push_back(static_cast<std::uint8_t>(value & 0xff));
}

void DataOutputBuffer::writeInt(int value)
{
    data.push_back(static_cast<std::uint8_t>((value >> 24) & 0xff));
    data.push_back(static_cast<std::uint8_t>((value >> 16) & 0xff));
    data.push_back(static_cast<std::uint8_t>((value >> 8) & 0xff));
    data.push_back(static_cast<std::uint8_t>(value & 0xff));
}

void DataOutputBuffer::writeLong(std::int64_t value)
{
    writeInt(static_cast<int32_t>(static_cast<std::uint64_t>(value) >> 32));
    writeInt(static_cast<int32_t>(value & 0xffffffffU));
}

void DataOutputBuffer::writeFloat(float value)
{
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    writeInt(static_cast<int32_t>(bits));
}

void DataOutputBuffer::writeDouble(double value)
{
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    writeLong(static_cast<std::int64_t>(bits));
}

void DataOutputBuffer::writeChar(std::uint16_t value)
{
    writeShort(static_cast<int>(value));
}

void DataOutputBuffer::writeBoolean(bool flag)
{
    writeByte(flag ? 1 : 0);
}

void DataOutputBuffer::writeBytes(const std::uint8_t* buffer, std::size_t length)
{
    data.insert(data.end(), buffer, buffer + length);
}

const std::vector<std::uint8_t>& DataOutputBuffer::getData() const
{
    return data;
}

std::size_t DataOutputBuffer::size() const
{
    return data.size();
}

} // namespace RevisionEngine