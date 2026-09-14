#include "nbt/NBTIO.h"

#include <charconv>
#include <cstring>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <vector>

namespace RevisionEngine::nbt::io
{
namespace
{

[[noreturn]] void throwEof()
{
    throw std::runtime_error("NBT: unexpected end of data");
}

[[noreturn]] void throwUtf(const char* message)
{
    throw std::runtime_error(std::string("NBT: ") + message);
}

void writeBytesChecked(std::ostream& out, const std::uint8_t* data, std::size_t count)
{
    if (count > 0)
    {
        out.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(count));
        if (!out)
        {
            throwEof();
        }
    }
}

void readBytesChecked(std::istream& in, std::uint8_t* data, std::size_t count)
{
    if (count > 0)
    {
        in.read(reinterpret_cast<char*>(data), static_cast<std::streamsize>(count));
        if (in.gcount() != static_cast<std::streamsize>(count))
        {
            throwEof();
        }
    }
}

std::uint32_t decodeUtf8(const char* data, std::size_t length, std::size_t& index)
{
    const std::uint8_t b0 = static_cast<std::uint8_t>(data[index]);
    if (b0 < 0x80)
    {
        index += 1;
        return b0;
    }
    if ((b0 & 0xE0) == 0xC0)
    {
        if (index + 1 >= length)
        {
            throwUtf("truncated UTF-8 sequence");
        }
        const std::uint8_t b1 = static_cast<std::uint8_t>(data[index + 1]);
        if ((b1 & 0xC0) != 0x80)
        {
            throwUtf("malformed UTF-8 sequence");
        }
        index += 2;
        return static_cast<std::uint32_t>((b0 & 0x1F) << 6) | static_cast<std::uint32_t>(b1 & 0x3F);
    }
    if ((b0 & 0xF0) == 0xE0)
    {
        if (index + 2 >= length)
        {
            throwUtf("truncated UTF-8 sequence");
        }
        const std::uint8_t b1 = static_cast<std::uint8_t>(data[index + 1]);
        const std::uint8_t b2 = static_cast<std::uint8_t>(data[index + 2]);
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80)
        {
            throwUtf("malformed UTF-8 sequence");
        }
        index += 3;
        return static_cast<std::uint32_t>((b0 & 0x0F) << 12) |
               static_cast<std::uint32_t>((b1 & 0x3F) << 6) |
               static_cast<std::uint32_t>(b2 & 0x3F);
    }
    if ((b0 & 0xF8) == 0xF0)
    {
        if (index + 3 >= length)
        {
            throwUtf("truncated UTF-8 sequence");
        }
        const std::uint8_t b1 = static_cast<std::uint8_t>(data[index + 1]);
        const std::uint8_t b2 = static_cast<std::uint8_t>(data[index + 2]);
        const std::uint8_t b3 = static_cast<std::uint8_t>(data[index + 3]);
        if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80)
        {
            throwUtf("malformed UTF-8 sequence");
        }
        index += 4;
        return static_cast<std::uint32_t>((b0 & 0x07) << 18) |
               static_cast<std::uint32_t>((b1 & 0x3F) << 12) |
               static_cast<std::uint32_t>((b2 & 0x3F) << 6) |
               static_cast<std::uint32_t>(b3 & 0x3F);
    }
    throwUtf("malformed UTF-8 sequence");
}

void appendUtf8(std::string& out, std::uint32_t codepoint)
{
    if (codepoint <= 0x7F)
    {
        out += static_cast<char>(codepoint);
    }
    else if (codepoint <= 0x7FF)
    {
        out += static_cast<char>(0xC0 | (codepoint >> 6));
        out += static_cast<char>(0x80 | (codepoint & 0x3F));
    }
    else if (codepoint <= 0xFFFF)
    {
        out += static_cast<char>(0xE0 | (codepoint >> 12));
        out += static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codepoint & 0x3F));
    }
    else
    {
        out += static_cast<char>(0xF0 | (codepoint >> 18));
        out += static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (codepoint & 0x3F));
    }
}

void appendModifiedUtf8(std::vector<std::uint8_t>& out, std::uint32_t codepoint)
{
    if (codepoint == 0)
    {
        out.push_back(0xC0);
        out.push_back(0x80);
    }
    else if (codepoint <= 0x7F)
    {
        out.push_back(static_cast<std::uint8_t>(codepoint));
    }
    else if (codepoint <= 0x7FF)
    {
        out.push_back(static_cast<std::uint8_t>(0xC0 | (codepoint >> 6)));
        out.push_back(static_cast<std::uint8_t>(0x80 | (codepoint & 0x3F)));
    }
    else if (codepoint <= 0xFFFF)
    {
        out.push_back(static_cast<std::uint8_t>(0xE0 | (codepoint >> 12)));
        out.push_back(static_cast<std::uint8_t>(0x80 | ((codepoint >> 6) & 0x3F)));
        out.push_back(static_cast<std::uint8_t>(0x80 | (codepoint & 0x3F)));
    }
    else
    {
        const std::uint32_t high = 0xD800 + ((codepoint - 0x10000) >> 10);
        const std::uint32_t low = 0xDC00 + ((codepoint - 0x10000) & 0x3FF);
        appendModifiedUtf8(out, high);
        appendModifiedUtf8(out, low);
    }
}

std::string floatingPointToString(double value)
{
    char buffer[64];
    const std::to_chars_result result = std::to_chars(buffer, buffer + sizeof(buffer), value);
    std::string text(buffer, result.ptr);
    if (text.find('.') == std::string::npos && text.find('e') == std::string::npos && text.find('E') == std::string::npos)
    {
        text += ".0";
    }
    return text;
}

} // namespace

void writeByte(std::ostream& out, std::int8_t value)
{
    const std::uint8_t byte = static_cast<std::uint8_t>(value);
    writeBytesChecked(out, &byte, 1);
}

void writeShort(std::ostream& out, std::int16_t value)
{
    const std::uint16_t bits = static_cast<std::uint16_t>(value);
    const std::uint8_t bytes[2] = {static_cast<std::uint8_t>(bits >> 8), static_cast<std::uint8_t>(bits & 0xFF)};
    writeBytesChecked(out, bytes, 2);
}

void writeInt(std::ostream& out, std::int32_t value)
{
    const std::uint32_t bits = static_cast<std::uint32_t>(value);
    const std::uint8_t bytes[4] = {static_cast<std::uint8_t>(bits >> 24), static_cast<std::uint8_t>((bits >> 16) & 0xFF), static_cast<std::uint8_t>((bits >> 8) & 0xFF), static_cast<std::uint8_t>(bits & 0xFF)};
    writeBytesChecked(out, bytes, 4);
}

void writeLong(std::ostream& out, std::int64_t value)
{
    const std::uint64_t bits = static_cast<std::uint64_t>(value);
    const std::uint8_t bytes[8] = {static_cast<std::uint8_t>(bits >> 56), static_cast<std::uint8_t>((bits >> 48) & 0xFF), static_cast<std::uint8_t>((bits >> 40) & 0xFF), static_cast<std::uint8_t>((bits >> 32) & 0xFF), static_cast<std::uint8_t>((bits >> 24) & 0xFF), static_cast<std::uint8_t>((bits >> 16) & 0xFF), static_cast<std::uint8_t>((bits >> 8) & 0xFF), static_cast<std::uint8_t>(bits & 0xFF)};
    writeBytesChecked(out, bytes, 8);
}

void writeFloat(std::ostream& out, float value)
{
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    writeInt(out, static_cast<std::int32_t>(bits));
}

void writeDouble(std::ostream& out, double value)
{
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    writeLong(out, static_cast<std::int64_t>(bits));
}

void writeBytes(std::ostream& out, const std::uint8_t* data, std::size_t count)
{
    writeBytesChecked(out, data, count);
}

void writeUTF(std::ostream& out, const std::string& utf8)
{
    std::vector<std::uint8_t> encoded;
    std::size_t index = 0;
    const std::size_t length = utf8.size();
    while (index < length)
    {
        const std::uint32_t codepoint = decodeUtf8(utf8.data(), length, index);
        appendModifiedUtf8(encoded, codepoint);
    }
    if (encoded.size() > 65535)
    {
        throwUtf("encoded string too long");
    }
    writeShort(out, static_cast<std::int16_t>(static_cast<std::uint16_t>(encoded.size())));
    writeBytesChecked(out, encoded.data(), encoded.size());
}

std::int8_t readByte(std::istream& in)
{
    std::uint8_t byte = 0;
    readBytesChecked(in, &byte, 1);
    return static_cast<std::int8_t>(byte);
}

std::int16_t readShort(std::istream& in)
{
    std::uint8_t bytes[2] = {0, 0};
    readBytesChecked(in, bytes, 2);
    return static_cast<std::int16_t>(static_cast<std::uint16_t>((static_cast<std::uint16_t>(bytes[0]) << 8) | bytes[1]));
}

std::int32_t readInt(std::istream& in)
{
    std::uint8_t bytes[4] = {0, 0, 0, 0};
    readBytesChecked(in, bytes, 4);
    const std::uint32_t bits = (static_cast<std::uint32_t>(bytes[0]) << 24) | (static_cast<std::uint32_t>(bytes[1]) << 16) | (static_cast<std::uint32_t>(bytes[2]) << 8) | static_cast<std::uint32_t>(bytes[3]);
    return static_cast<std::int32_t>(bits);
}

std::int64_t readLong(std::istream& in)
{
    std::uint8_t bytes[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    readBytesChecked(in, bytes, 8);
    std::uint64_t bits = 0;
    for (int i = 0; i < 8; i++)
    {
        bits = (bits << 8) | bytes[i];
    }
    return static_cast<std::int64_t>(bits);
}

float readFloat(std::istream& in)
{
    const std::uint32_t bits = static_cast<std::uint32_t>(readInt(in));
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

double readDouble(std::istream& in)
{
    const std::uint64_t bits = static_cast<std::uint64_t>(readLong(in));
    double value = 0.0;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

void readFully(std::istream& in, std::uint8_t* data, std::size_t count)
{
    readBytesChecked(in, data, count);
}

std::string readUTF(std::istream& in)
{
    const std::uint16_t count = static_cast<std::uint16_t>(readShort(in));
    std::vector<std::uint8_t> bytes(count);
    readBytesChecked(in, bytes.data(), bytes.size());

    std::string out;
    std::size_t index = 0;
    while (index < bytes.size())
    {
        const std::uint8_t b0 = bytes[index];
        if (b0 < 0x80)
        {
            out += static_cast<char>(b0);
            index += 1;
            continue;
        }
        if ((b0 & 0xE0) == 0xC0)
        {
            if (index + 1 >= bytes.size())
            {
                throwUtf("truncated modified UTF-8 sequence");
            }
            const std::uint8_t b1 = bytes[index + 1];
            if ((b1 & 0xC0) != 0x80)
            {
                throwUtf("malformed modified UTF-8 sequence");
            }
            const std::uint32_t codepoint = static_cast<std::uint32_t>((b0 & 0x1F) << 6) | static_cast<std::uint32_t>(b1 & 0x3F);
            if (codepoint == 0)
            {
                out += '\0';
            }
            else if (codepoint < 0x80)
            {
                throwUtf("malformed modified UTF-8 sequence");
            }
            else
            {
                appendUtf8(out, codepoint);
            }
            index += 2;
            continue;
        }
        if ((b0 & 0xF0) == 0xE0)
        {
            if (index + 2 >= bytes.size())
            {
                throwUtf("truncated modified UTF-8 sequence");
            }
            const std::uint8_t b1 = bytes[index + 1];
            const std::uint8_t b2 = bytes[index + 2];
            if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80)
            {
                throwUtf("malformed modified UTF-8 sequence");
            }
            const std::uint32_t codepoint = static_cast<std::uint32_t>((b0 & 0x0F) << 12) | static_cast<std::uint32_t>((b1 & 0x3F) << 6) | static_cast<std::uint32_t>(b2 & 0x3F);
            if (codepoint >= 0xD800 && codepoint <= 0xDBFF)
            {
                if (index + 5 < bytes.size())
                {
                    const std::uint8_t c0 = bytes[index + 3];
                    const std::uint8_t c1 = bytes[index + 4];
                    const std::uint8_t c2 = bytes[index + 5];
                    if ((c0 & 0xF0) == 0xE0 && (c1 & 0xC0) == 0x80 && (c2 & 0xC0) == 0x80)
                    {
                        const std::uint32_t low = static_cast<std::uint32_t>((c0 & 0x0F) << 12) | static_cast<std::uint32_t>((c1 & 0x3F) << 6) | static_cast<std::uint32_t>(c2 & 0x3F);
                        if (low >= 0xDC00 && low <= 0xDFFF)
                        {
                            const std::uint32_t full = 0x10000 + ((codepoint - 0xD800) << 10) + (low - 0xDC00);
                            appendUtf8(out, full);
                            index += 6;
                            continue;
                        }
                    }
                }
                throwUtf("malformed surrogate pair");
            }
            if (codepoint >= 0xDC00 && codepoint <= 0xDFFF)
            {
                throwUtf("malformed surrogate pair");
            }
            appendUtf8(out, codepoint);
            index += 3;
            continue;
        }
        if ((b0 & 0xF8) == 0xF0)
        {
            if (index + 3 >= bytes.size())
            {
                throwUtf("truncated modified UTF-8 sequence");
            }
            const std::uint8_t b1 = bytes[index + 1];
            const std::uint8_t b2 = bytes[index + 2];
            const std::uint8_t b3 = bytes[index + 3];
            if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80)
            {
                throwUtf("malformed modified UTF-8 sequence");
            }
            const std::uint32_t codepoint = static_cast<std::uint32_t>((b0 & 0x07) << 18) | static_cast<std::uint32_t>((b1 & 0x3F) << 12) | static_cast<std::uint32_t>((b2 & 0x3F) << 6) | static_cast<std::uint32_t>(b3 & 0x3F);
            appendUtf8(out, codepoint);
            index += 4;
            continue;
        }
        throwUtf("malformed modified UTF-8 sequence");
    }
    return out;
}

std::string valueToString(std::int8_t value)
{
    return std::to_string(static_cast<int>(value));
}

std::string valueToString(std::int16_t value)
{
    return std::to_string(value);
}

std::string valueToString(std::int32_t value)
{
    return std::to_string(value);
}

std::string valueToString(std::int64_t value)
{
    return std::to_string(value);
}

std::string valueToString(float value)
{
    return floatingPointToString(value);
}

std::string valueToString(double value)
{
    return floatingPointToString(value);
}

} // namespace RevisionEngine::nbt::io
