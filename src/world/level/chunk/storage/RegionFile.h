#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <ios>
#include <istream>
#include <mutex>
#include <ostream>
#include <string>
#include <vector>

#include "world/level/chunk/storage/RegionFileChunkBuffer.h"

namespace RevisionEngine
{

// Writes one compressed chunk into a region file.
class ChunkDataOutputStream : public std::ostream
{
public:
    class DeflateStreambuf : public std::streambuf
{
    public:
        RegionFileChunkBuffer& sink;
        void* deflateState;
        bool finished;

        DeflateStreambuf(RegionFileChunkBuffer& sink);
        ~DeflateStreambuf() override;

    protected:
        std::streamsize xsputn(const char* s, std::streamsize n) override;
        int overflow(int ch) override;
        int sync() override;
    };

    RegionFileChunkBuffer chunkBuffer;
    DeflateStreambuf m_buf;

    ChunkDataOutputStream(RegionFile& regionfile, int i, int j);
    ~ChunkDataOutputStream() override;
};

// Stores chunks in a 32x32 sector region file with compressed payloads.
class RegionFile
{
public:
    static const char emptySector[4096];

    const std::filesystem::path fileName;
    std::fstream dataFile;
    mutable std::mutex ioMutex;
    int offsets[1024];
    int chunkTimestamps[1024];
    std::vector<bool> sectorFree;
    int sizeDelta;
    std::int64_t lastModified;
    bool readOnly;
    bool writeWarned;

    RegionFile(const std::filesystem::path& file);

    void debug(const std::string& s);
    void debugln(const std::string& s);
    void debug(const std::string& s, int i, int j, const std::string& s1);
    void debug(const std::string& s, int i, int j, int k, const std::string& s1);
    void debugln(const std::string& s, int i, int j, const std::string& s1);

    std::istream* getChunkDataInputStream(int i, int j);
    ChunkDataOutputStream* getChunkDataOutputStream(int i, int j);

    void write(int i, int j, const std::uint8_t* bytes, int k);
    void write(int i, const std::uint8_t* bytes, int j);
    bool outOfBounds(int i, int j);
    int getOffset(int i, int j);
    void setOffset(int i, int j, int k);
    void setChunkTimestamp(int i, int j, int k);
    void close();

    void openRw(const std::filesystem::path& p);
    void seekFile(std::int64_t pos);
    std::int64_t fileLength();
    std::int32_t readInt();
    std::int8_t readByte();
    std::streamsize readBytes(std::uint8_t* data, std::size_t n);
    void writeInt(std::int32_t v);
    void writeByte(std::int32_t v);
    void writeBytes(const std::uint8_t* data, std::size_t n);
    int indexOfTrue();
};

} // namespace RevisionEngine
