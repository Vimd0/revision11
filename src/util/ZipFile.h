#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace RevisionEngine
{

// java.util.zip.ZipEntry equivalent, reduced to what TexturePackCustom uses.
class ZipEntry
{
public:
    std::string name;
    std::uint32_t compressionMethod;
    std::uint32_t compressedSize;
    std::uint32_t uncompressedSize;
    std::uint32_t localHeaderOffset;
};

// Minimal java.util.zip.ZipFile replacement built on the already-linked zlib.
// Reads the whole archive into memory, locates the End Of Central Directory
// record, walks the central directory into an entry map, and decompresses a
// single entry on demand with inflate(). Only the store (0) and deflate (8)
// compression methods are handled; other methods fail like an unreadable
// entry would in Java (getEntry returns null / getInputStream fails).
class ZipFile
{
public:
    ZipFile();
    explicit ZipFile(const std::string& path);
    ~ZipFile();

    ZipFile(const ZipFile&) = delete;
    ZipFile& operator=(const ZipFile&) = delete;

    bool isOpen() const;

    // getEntry(String): returns the entry, or nullptr when absent.
    const ZipEntry* getEntry(const std::string& name) const;

    // getInputStream(ZipEntry): decompresses the whole entry. Returns nullptr
    // when the entry cannot be read (bad CRC unsupported/compression, etc.).
    std::shared_ptr<std::vector<unsigned char>> getInputStream(const ZipEntry& entry);

    // close(): discards the archive. Matches Java: further getEntry calls find nothing.
    void close();

private:
    bool open_;
    std::vector<unsigned char> data_;
    std::map<std::string, ZipEntry> entries_;

    std::uint32_t readU32(std::size_t off) const;
    std::uint16_t readU16(std::size_t off) const;
    void parse();
};

} // namespace RevisionEngine
