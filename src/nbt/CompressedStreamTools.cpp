#include "nbt/CompressedStreamTools.h"

#include "nbt/NBTBase.h"
#include "nbt/NBTTagCompound.h"

#include <zlib/zlib.h>

#include <array>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace RevisionEngine::nbt
{
namespace
{

std::vector<std::uint8_t> readAll(std::istream& in)
{
    std::vector<std::uint8_t> data;
    std::array<char, 4096> buffer;
    for (;;)
    {
        in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const std::streamsize got = in.gcount();
        if (got > 0)
        {
            data.insert(data.end(), buffer.begin(), buffer.begin() + got);
        }
        if (in.eof())
        {
            break;
        }
        if (got == 0)
        {
            throw std::runtime_error("NBT: error reading input stream");
        }
    }
    return data;
}

std::string streamToString(const std::vector<std::uint8_t>& data)
{
    return std::string(data.begin(), data.end());
}

std::vector<std::uint8_t> gzipInflate(const std::vector<std::uint8_t>& input)
{
    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    if (inflateInit2(&stream, 16 + MAX_WBITS) != Z_OK)
    {
        throw std::runtime_error("NBT: failed to initialize gzip inflater");
    }

    std::vector<std::uint8_t> output;
    const std::size_t chunk = 65536;
    int result = Z_OK;
    stream.next_in = const_cast<Bytef*>(input.data());
    stream.avail_in = static_cast<uInt>(input.size());
    do
    {
        const std::size_t old = output.size();
        output.resize(old + chunk);
        stream.next_out = output.data() + old;
        stream.avail_out = static_cast<uInt>(chunk);
        result = inflate(&stream, Z_NO_FLUSH);
        output.resize(old + (chunk - stream.avail_out));
    } while (result == Z_OK && stream.avail_out == 0);

    const std::string error = stream.msg == nullptr ? "" : stream.msg;
    inflateEnd(&stream);
    if (result != Z_STREAM_END)
    {
        throw std::runtime_error("NBT: gzip decompression failed (" + error + ")");
    }
    return output;
}

std::vector<std::uint8_t> gzipDeflate(const std::vector<std::uint8_t>& input)
{
    std::vector<std::uint8_t> output;
    const std::uint8_t header[10] = {0x1F, 0x8B, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF};
    output.insert(output.end(), header, header + 10);

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    if (deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    {
        throw std::runtime_error("NBT: failed to initialize gzip deflater");
    }

    const std::size_t chunk = 65536;
    int result = Z_OK;
    stream.next_in = const_cast<Bytef*>(input.data());
    stream.avail_in = static_cast<uInt>(input.size());
    do
    {
        const std::size_t old = output.size();
        output.resize(old + chunk);
        stream.next_out = output.data() + old;
        stream.avail_out = static_cast<uInt>(chunk);
        result = deflate(&stream, Z_FINISH);
        output.resize(old + (chunk - stream.avail_out));
    } while (result == Z_OK);

    const std::string error = stream.msg == nullptr ? "" : stream.msg;
    deflateEnd(&stream);
    if (result != Z_STREAM_END)
    {
        throw std::runtime_error("NBT: gzip compression failed (" + error + ")");
    }

    const uLong crc = crc32(crc32(0L, Z_NULL, 0), input.data(), static_cast<uInt>(input.size()));
    const uLong isize = static_cast<uLong>(input.size() & 0xFFFFFFFFUL);
    for (int i = 0; i < 4; i++)
    {
        output.push_back(static_cast<std::uint8_t>((crc >> (8 * i)) & 0xFF));
    }
    for (int i = 0; i < 4; i++)
    {
        output.push_back(static_cast<std::uint8_t>((isize >> (8 * i)) & 0xFF));
    }
    return output;
}

} // namespace

NBTTagCompound* CompressedStreamTools::loadGzippedCompoundFromInputStream(std::istream& in)
{
    const std::vector<std::uint8_t> inflated = gzipInflate(readAll(in));
    std::istringstream memory(streamToString(inflated), std::ios::binary);
    return read(memory);
}

void CompressedStreamTools::writeGzippedCompoundToOutputStream(const NBTTagCompound& tag, std::ostream& out)
{
    std::ostringstream memory(std::ios::binary);
    writeTo(tag, memory);
    const std::string raw = memory.str();
    const std::vector<std::uint8_t> compressed = gzipDeflate(std::vector<std::uint8_t>(raw.begin(), raw.end()));
    out.write(reinterpret_cast<const char*>(compressed.data()), static_cast<std::streamsize>(compressed.size()));
}

NBTTagCompound* CompressedStreamTools::loadMapFromByteArray(const std::vector<std::uint8_t>& data)
{
    const std::vector<std::uint8_t> inflated = gzipInflate(data);
    std::istringstream memory(streamToString(inflated), std::ios::binary);
    return read(memory);
}

std::vector<std::uint8_t> CompressedStreamTools::writeMapToByteArray(const NBTTagCompound& tag)
{
    std::ostringstream memory(std::ios::binary);
    writeTo(tag, memory);
    const std::string raw = memory.str();
    return gzipDeflate(std::vector<std::uint8_t>(raw.begin(), raw.end()));
}

void CompressedStreamTools::saveMapToFileWithBackup(const NBTTagCompound& tag, const std::string& path)
{
    const std::string temporary = path + "_tmp";
    std::remove(temporary.c_str());
    saveMapToFile(tag, temporary);
    std::remove(path.c_str());
    if (std::ifstream(path.c_str()))
    {
        throw std::runtime_error("Failed to delete " + path);
    }
    if (std::rename(temporary.c_str(), path.c_str()) != 0)
    {
        throw std::runtime_error("Failed to rename " + temporary + " to " + path);
    }
}

void CompressedStreamTools::saveMapToFile(const NBTTagCompound& tag, const std::string& path)
{
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out)
    {
        throw std::runtime_error("Failed to open " + path);
    }
    writeTo(tag, out);
}

NBTTagCompound* CompressedStreamTools::writeMapToFileUncompressed(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        return nullptr;
    }
    return read(in);
}

NBTTagCompound* CompressedStreamTools::read(std::istream& in)
{
    NBTBase* tag = NBTBase::readTag(in);
    NBTTagCompound* compound = dynamic_cast<NBTTagCompound*>(tag);
    if (compound == nullptr)
    {
        delete tag;
        throw std::runtime_error("Root tag must be a named compound tag");
    }
    return compound;
}

void CompressedStreamTools::writeTo(const NBTTagCompound& tag, std::ostream& out)
{
    NBTBase::writeTag(tag, out);
}

} // namespace RevisionEngine::nbt
