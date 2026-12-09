#pragma once

#include <chrono>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace RevisionEngine
{

inline long long currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

// Thrown when a packet ends before all expected bytes are read.
class EndOfStreamError : public std::runtime_error
{
public:
    EndOfStreamError() : std::runtime_error("end of stream")
    {
    }

    explicit EndOfStreamError(const std::string& message) : std::runtime_error(message)
    {
    }
};

// Reads big-endian primitives from a byte buffer or a stream source.
class DataInputBuffer
{
public:
    typedef std::function<std::size_t(std::uint8_t*, std::size_t)> ReadSource;

    DataInputBuffer(const std::uint8_t* data, std::size_t size);
    explicit DataInputBuffer(const std::vector<std::uint8_t>& data);
    explicit DataInputBuffer(ReadSource source);

    std::size_t remaining() const;
    std::size_t position() const;

    int readUnsignedByte();
    int readByte();
    int readUnsignedShort();
    int readShort();
    int readInt();
    std::int64_t readLong();
    float readFloat();
    double readDouble();
    std::uint16_t readChar();
    bool readBoolean();

    void readFully(std::uint8_t* buffer, std::size_t length);
    std::vector<std::uint8_t> readBytes(std::size_t length);

    int readByteOrEof();

private:
    void require(std::size_t length);
    void refill(std::size_t need);

    const std::uint8_t* data;
    std::size_t size;
    std::size_t pos;
    std::vector<std::uint8_t> owned;
    ReadSource source;
};

// Builds a big-endian byte buffer for outgoing packets.
class DataOutputBuffer
{
public:
    DataOutputBuffer();

    void writeByte(int value);
    void writeShort(int value);
    void writeInt(int value);
    void writeLong(std::int64_t value);
    void writeFloat(float value);
    void writeDouble(double value);
    void writeChar(std::uint16_t value);
    void writeBoolean(bool flag);
    void writeBytes(const std::uint8_t* buffer, std::size_t length);

    const std::vector<std::uint8_t>& getData() const;
    std::size_t size() const;

private:
    std::vector<std::uint8_t> data;
};

} // namespace RevisionEngine