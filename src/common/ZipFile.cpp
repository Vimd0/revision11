#include "common/ZipFile.h"

#include <zlib/zlib.h>

#include <cstdio>
#include <cstring>

namespace RevisionEngine
{

namespace
{

constexpr std::uint32_t EOCD_SIGNATURE = 0x06054b50;
constexpr std::uint32_t CEN_SIGNATURE = 0x02014b50;
constexpr std::uint32_t LOCAL_SIGNATURE = 0x04034b50;
constexpr std::uint16_t METHOD_STORE = 0;
constexpr std::uint16_t METHOD_DEFLATE = 8;

} // namespace

ZipFile::ZipFile() : open_(false)
{
}

ZipFile::ZipFile(const std::string& path) : open_(false)
{
    std::FILE* file = std::fopen(path.c_str(), "rb");
    if (file == nullptr)
    {
        return;
    }
    std::fseek(file, 0, SEEK_END);
    const long length = std::ftell(file);
    std::fseek(file, 0, SEEK_SET);
    if (length > 0)
    {
        data_.resize(static_cast<std::size_t>(length));
        const std::size_t read = std::fread(data_.data(), 1, static_cast<std::size_t>(length), file);
        if (read != static_cast<std::size_t>(length))
        {
            data_.clear();
            std::fclose(file);
            return;
        }
    }
    std::fclose(file);
    parse();
}

ZipFile::~ZipFile()
{
    close();
}

bool ZipFile::isOpen() const
{
    return open_;
}

std::uint32_t ZipFile::readU32(std::size_t off) const
{
    if (off + 4 > data_.size())
    {
        return 0;
    }
    return static_cast<std::uint32_t>(data_[off]) | (static_cast<std::uint32_t>(data_[off + 1]) << 8) | (static_cast<std::uint32_t>(data_[off + 2]) << 16) | (static_cast<std::uint32_t>(data_[off + 3]) << 24);
}

std::uint16_t ZipFile::readU16(std::size_t off) const
{
    if (off + 2 > data_.size())
    {
        return 0;
    }
    return static_cast<std::uint16_t>(data_[off])
        | (static_cast<std::uint16_t>(data_[off + 1]) << 8);
}

void ZipFile::parse()
{
    if (data_.size() < 22)
    {
        return;
    }
    // Locate the End Of Central Directory record by scanning backwards from
    // the end for the 0x06054b50 signature (max 64 KiB comment).
    std::size_t eocd = data_.size();
    const std::size_t scanStart = data_.size() > 0x10000 + 22 ? data_.size() - (0x10000 + 22) : 0;
    for (std::size_t i = data_.size() - 22; i >= scanStart; i--)
    {
        if (readU32(i) == EOCD_SIGNATURE)
        {
            eocd = i;
            break;
        }
        if (i == 0)
        {
            break;
        }
    }
    if (eocd == data_.size())
    {
        return;
    }

    const std::uint32_t entryCount = readU16(eocd + 10);
    const std::uint32_t centralDirOffset = readU32(eocd + 16);

    std::size_t off = centralDirOffset;
    for (std::uint32_t i = 0; i < entryCount && off + 46 <= data_.size(); i++)
    {
        if (readU32(off) != CEN_SIGNATURE)
        {
            break;
        }
        const std::uint16_t method = readU16(off + 10);
        const std::uint16_t nameLength = readU16(off + 28);
        const std::uint16_t extraLength = readU16(off + 30);
        const std::uint16_t commentLength = readU16(off + 32);
        if (off + 46 + nameLength > data_.size())
        {
            break;
        }
        ZipEntry entry;
        entry.name.assign(reinterpret_cast<const char*>(data_.data() + off + 46), nameLength);
        entry.compressionMethod = method;
        entry.compressedSize = readU32(off + 20);
        entry.uncompressedSize = readU32(off + 24);
        entry.localHeaderOffset = readU32(off + 42);
        entries_[entry.name] = entry;
        off += 46 + static_cast<std::size_t>(nameLength) + extraLength + commentLength;
    }
    open_ = !entries_.empty();
}

const ZipEntry* ZipFile::getEntry(const std::string& name) const
{
    if (!open_)
    {
        return nullptr;
    }
    std::map<std::string, ZipEntry>::const_iterator it = entries_.find(name);
    return it != entries_.end() ? &it->second : nullptr;
}

std::shared_ptr<std::vector<unsigned char>> ZipFile::getInputStream(const ZipEntry& entry)
{
    if (!open_)
    {
        return nullptr;
    }
    // ZIP64 encodes sizes as 0xFFFFFFFF (real values live in an extra field
    // this parser does not understand). Reject the sentinel and other
    // implausible sizes up front instead of allocating gigabytes.
    if (entry.uncompressedSize >= 0xFFFFFFF0u)
    {
        return nullptr;
    }
    const std::size_t localOff = entry.localHeaderOffset;
    if (localOff + 30 > data_.size() || readU32(localOff) != LOCAL_SIGNATURE)
    {
        return nullptr;
    }
    const std::uint16_t nameLength = readU16(localOff + 26);
    const std::uint16_t extraLength = readU16(localOff + 28);
    const std::size_t dataStart = localOff + 30 + nameLength + extraLength;
    if (dataStart > data_.size() || entry.compressedSize > data_.size() - dataStart)
    {
        return nullptr;
    }
    std::shared_ptr<std::vector<unsigned char>> result =
        std::make_shared<std::vector<unsigned char>>(static_cast<std::size_t>(entry.uncompressedSize));

    if (entry.compressionMethod == METHOD_STORE)
    {
        // A STORED entry keeps its data uncompressed, so the sizes must
        // match; otherwise the memcpy below would overrun the buffer.
        if (entry.compressedSize != entry.uncompressedSize)
        {
            return nullptr;
        }
        std::memcpy(result->data(), data_.data() + dataStart, static_cast<std::size_t>(entry.compressedSize));
        return result;
    }

    if (entry.compressionMethod == METHOD_DEFLATE)
    {
        z_stream stream;
        std::memset(&stream, 0, sizeof(stream));
        // Raw DEFLATE stream (no zlib header): windowBits = -15.
        if (inflateInit2(&stream, -MAX_WBITS) != Z_OK)
        {
            return nullptr;
        }
        stream.next_in = const_cast<Bytef*>(reinterpret_cast<const Bytef*>(data_.data() + dataStart));
        stream.avail_in = static_cast<uInt>(entry.compressedSize);
        stream.next_out = reinterpret_cast<Bytef*>(result->data());
        stream.avail_out = static_cast<uInt>(entry.uncompressedSize);
        const int status = inflate(&stream, Z_FINISH);
        inflateEnd(&stream);
        // zlib never writes past stream.avail_out, but bail if the entry
        // expands beyond its declared size instead of returning a short read.
        if (status != Z_STREAM_END || stream.total_out != entry.uncompressedSize)
        {
            return nullptr;
        }
        return result;
    }

    return nullptr;
}

void ZipFile::close()
{
    open_ = false;
    entries_.clear();
    data_.clear();
}

} // namespace RevisionEngine
