#include "world/level/chunk/storage/RegionFile.h"

#include "platform/AppPlatform.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <sstream>
#include <stdexcept>
#include <sys/stat.h>

#include "zlib/zlib.h"

namespace RevisionEngine
{

namespace
{

struct DeflateState
{
    z_stream strm;
    RegionFileChunkBuffer* sink;
};

DeflateState* deflateCreate(RegionFileChunkBuffer* sink)
{
    DeflateState* s = new DeflateState();
    std::memset(&s->strm, 0, sizeof(z_stream));
    s->sink = sink;
    if (deflateInit2(&s->strm, Z_DEFAULT_COMPRESSION, Z_DEFLATED, MAX_WBITS, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    {
        delete s;
        throw std::ios_base::failure("deflateInit2 failed");
    }
    return s;
}

void deflateFeed(DeflateState* s, const std::uint8_t* data, std::size_t n)
{
    s->strm.next_in = const_cast<std::uint8_t*>(data);
    s->strm.avail_in = static_cast<uInt>(n);
    do
    {
        std::uint8_t out[512];
        s->strm.next_out = out;
        s->strm.avail_out = sizeof(out);
        int ret = deflate(&s->strm, Z_NO_FLUSH);
        if (ret != Z_OK) throw std::ios_base::failure("deflate failed");
        s->sink->write(out, sizeof(out) - s->strm.avail_out);
    }
    while (s->strm.avail_in != 0);
}

void deflateFinish(DeflateState* s)
{
    int ret;
    do
    {
        std::uint8_t out[512];
        s->strm.next_out = out;
        s->strm.avail_out = sizeof(out);
        ret = deflate(&s->strm, Z_FINISH);
        if (ret != Z_OK && ret != Z_STREAM_END) throw std::ios_base::failure("deflate finish failed");
        s->sink->write(out, sizeof(out) - s->strm.avail_out);
    }
    while (ret != Z_STREAM_END);
}

void deflateDestroy(DeflateState* s)
{
    deflateEnd(&s->strm);
    delete s;
}

std::string inflateStream(const std::uint8_t* data, std::size_t n, int windowBits)
{
    z_stream strm;
    std::memset(&strm, 0, sizeof(strm));
    if (inflateInit2(&strm, windowBits) != Z_OK) throw std::ios_base::failure("inflateInit2 failed");
    std::string out;
    strm.next_in = const_cast<std::uint8_t*>(data);
    strm.avail_in = static_cast<uInt>(n);
    int ret;
    do
    {
        std::uint8_t buf[4096];
        strm.next_out = buf;
        strm.avail_out = sizeof(buf);
        ret = inflate(&strm, Z_NO_FLUSH);
        if (ret != Z_OK && ret != Z_STREAM_END)
        {
            inflateEnd(&strm);
            throw std::ios_base::failure("inflate failed");
        }
        out.append(reinterpret_cast<const char*>(buf), sizeof(buf) - strm.avail_out);
    }
    while (ret != Z_STREAM_END);
    inflateEnd(&strm);
    return out;
}

std::string gzipInflate(const std::uint8_t* data, std::size_t n)
{
    return inflateStream(data, n, 16 + MAX_WBITS);
}

std::string zlibInflate(const std::uint8_t* data, std::size_t n)
{
    return inflateStream(data, n, MAX_WBITS);
}

int currentTimestampSeconds()
{
    return static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count());
}

std::int64_t fileLastModifiedMillis(const std::filesystem::path& p)
{
#if defined(_WIN32)
    struct _stat64 st;
    if (_wstat64(p.c_str(), &st) != 0)
    {
        return 0;
    }
    return st.st_mtime * 1000LL;
#else
    struct stat st;
    if (::stat(p.c_str(), &st) != 0)
    {
        return 0;
    }
    return static_cast<std::int64_t>(st.st_mtime) * 1000LL;
#endif
}

} // namespace

const char RegionFile::emptySector[4096] = {};

ChunkDataOutputStream::DeflateStreambuf::DeflateStreambuf(RegionFileChunkBuffer& sink) : sink(sink), deflateState(deflateCreate(&sink)), finished(false)
{
}

ChunkDataOutputStream::DeflateStreambuf::~DeflateStreambuf()
{
    if (!finished)
    {
        finished = true;
        try
        {
            deflateFinish(static_cast<DeflateState*>(deflateState));
        }
        catch (...)
        {
        }
        try
        {
            sink.close();
        }
        catch (...)
        {
        }
    }
    deflateDestroy(static_cast<DeflateState*>(deflateState));
}

std::streamsize ChunkDataOutputStream::DeflateStreambuf::xsputn(const char* s, std::streamsize n)
{
    deflateFeed(static_cast<DeflateState*>(deflateState), reinterpret_cast<const std::uint8_t*>(s), static_cast<std::size_t>(n));
    return n;
}

int ChunkDataOutputStream::DeflateStreambuf::overflow(int ch)
{
    if (ch != EOF)
    {
        char c = static_cast<char>(ch);
        deflateFeed(static_cast<DeflateState*>(deflateState), reinterpret_cast<const std::uint8_t*>(&c), 1);
    }
    return ch;
}

int ChunkDataOutputStream::DeflateStreambuf::sync()
{
    return 0;
}

ChunkDataOutputStream::ChunkDataOutputStream(RegionFile& regionfile, int i, int j) : std::ostream(&m_buf), chunkBuffer(&regionfile, i, j), m_buf(chunkBuffer)
{
}

ChunkDataOutputStream::~ChunkDataOutputStream() = default;

RegionFile::RegionFile(const std::filesystem::path& file) : fileName(file), offsets{}, chunkTimestamps{}, sizeDelta(0), lastModified(0), readOnly(false), writeWarned(false)
{
    debugln("REGION LOAD " + fileName.string());
    try
    {
        std::error_code ec;
        if (std::filesystem::exists(file, ec))
        {
            lastModified = fileLastModifiedMillis(file);
        }
        openRw(file);
        if (!readOnly && fileLength() < 4096)
        {
            for (int i = 0; i < 1024; i++)
            {
                writeInt(0);
            }
            for (int j = 0; j < 1024; j++)
            {
                writeInt(0);
            }
            sizeDelta += 8192;
        }
        if (!readOnly && (fileLength() & 4095LL) != 0)
        {
            for (int k = 0; static_cast<std::int64_t>(k) < (fileLength() & 4095LL); k++)
            {
                writeByte(0);
            }
        }
        int l = static_cast<int>(fileLength() / 4096);
        if (l < 2)
        {
            // Fewer than the two header sectors: nothing can be read from it.
            throw std::ios_base::failure("region header is truncated");
        }
        sectorFree.assign(static_cast<std::size_t>(l), true);
        sectorFree.at(0) = false;
        sectorFree.at(1) = false;
        seekFile(0);
        for (int j1 = 0; j1 < 1024; j1++)
        {
            int l1 = readInt();
            offsets[j1] = l1;
            if (l1 == 0 || (l1 >> 8) + (l1 & 0xff) > static_cast<int>(sectorFree.size()))
            {
                continue;
            }
            for (int j2 = 0; j2 < (l1 & 0xff); j2++)
            {
                sectorFree[(l1 >> 8) + j2] = false;
            }
        }
        for (int k1 = 0; k1 < 1024; k1++)
        {
            chunkTimestamps[k1] = readInt();
        }
    }
    catch (const std::ios_base::failure&)
    {
        RevisionEngine::platform::logMessage("[region] cannot read %s\n", fileName.string().c_str());
    }
}

void RegionFile::debug(const std::string& s)
{
    (void)s;
}

void RegionFile::debugln(const std::string& s)
{
    debug(s + "\n");
}

void RegionFile::debug(const std::string& s, int i, int j, const std::string& s1)
{
    debug("REGION " + s + " " + fileName.filename().string() + "[" + std::to_string(i) + "," + std::to_string(j) + "] = " + s1);
}

void RegionFile::debug(const std::string& s, int i, int j, int k, const std::string& s1)
{
    debug("REGION " + s + " " + fileName.filename().string() + "[" + std::to_string(i) + "," + std::to_string(j) + "] " + std::to_string(k) + "B = " + s1);
}

void RegionFile::debugln(const std::string& s, int i, int j, const std::string& s1)
{
    debug(s, i, j, s1 + "\n");
}

std::istream* RegionFile::getChunkDataInputStream(int i, int j)
{
    std::lock_guard<std::mutex> lock(ioMutex);
    if (outOfBounds(i, j))
    {
        debugln("READ", i, j, "out of bounds");
        return nullptr;
    }
    try
    {
        int k = getOffset(i, j);
        if (k == 0)
        {
            return nullptr;
        }
        int l = k >> 8;
        int i1 = k & 0xff;
        if (l + i1 > static_cast<int>(sectorFree.size()))
        {
            debugln("READ", i, j, "invalid sector");
            return nullptr;
        }
        seekFile(static_cast<std::int64_t>(l) * 4096);
        int j1 = readInt();
        if (j1 < 1 || j1 > 4096 * i1)
        {
            debugln("READ", i, j, "invalid length: " + std::to_string(j1) + " > 4096 * " + std::to_string(i1));
            return nullptr;
        }
        std::int8_t byte0 = readByte();
        if (byte0 == 1)
        {
            std::vector<std::uint8_t> abyte0(static_cast<std::size_t>(j1 - 1));
            readBytes(abyte0.data(), abyte0.size());
            return new std::istringstream(gzipInflate(abyte0.data(), abyte0.size()));
        }
        if (byte0 == 2)
        {
            std::vector<std::uint8_t> abyte1(static_cast<std::size_t>(j1 - 1));
            readBytes(abyte1.data(), abyte1.size());
            return new std::istringstream(zlibInflate(abyte1.data(), abyte1.size()));
        }
        debugln("READ", i, j, "unknown version " + std::to_string(byte0));
        return nullptr;
    }
    catch (const std::ios_base::failure&)
    {
        debugln("READ", i, j, "exception");
    }
    return nullptr;
}

ChunkDataOutputStream* RegionFile::getChunkDataOutputStream(int i, int j)
{
    // Nothing can be written, so skip the deflate pass entirely.
    if (readOnly || outOfBounds(i, j))
    {
        return nullptr;
    }
    return new ChunkDataOutputStream(*this, i, j);
}

void RegionFile::write(int i, int j, const std::uint8_t* bytes, int k)
{
    std::lock_guard<std::mutex> lock(ioMutex);
    if (readOnly)
    {
        if (!writeWarned)
        {
            writeWarned = true;
            RevisionEngine::platform::logMessage("[region] %s is read-only; world edits will not be saved\n", fileName.string().c_str());
        }
        return;
    }
    try
    {
        int l = getOffset(i, j);
        int i1 = l >> 8;
        int l1 = l & 0xff;
        int i2 = (k + 5) / 4096 + 1;
        if (i2 >= 256)
        {
            return;
        }
        if (i1 != 0 && l1 == i2)
        {
            debug("SAVE", i, j, k, "rewrite");
            write(i1, bytes, k);
        }
        else
        {
            for (int j2 = 0; j2 < l1; j2++)
            {
                sectorFree[i1 + j2] = true;
            }
            int k2 = indexOfTrue();
            int l2 = 0;
            if (k2 != -1)
            {
                int i3 = k2;
                do
                {
                    if (i3 >= static_cast<int>(sectorFree.size()))
                    {
                        break;
                    }
                    if (l2 != 0)
                    {
                        if (sectorFree[i3])
                        {
                            l2++;
                        }
                        else
                        {
                            l2 = 0;
                        }
                    }
                    else if (sectorFree[i3])
                    {
                        k2 = i3;
                        l2 = 1;
                    }
                    if (l2 >= i2)
                    {
                        break;
                    }
                    i3++;
                }
                while (true);
            }
            if (l2 >= i2)
            {
                debug("SAVE", i, j, k, "reuse");
                int j1 = k2;
                setOffset(i, j, j1 << 8 | i2);
                for (int j3 = 0; j3 < i2; j3++)
                {
                    sectorFree[j1 + j3] = false;
                }
                write(j1, bytes, k);
            }
            else
            {
                debug("SAVE", i, j, k, "grow");
                seekFile(fileLength());
                int k1 = static_cast<int>(sectorFree.size());
                for (int k3 = 0; k3 < i2; k3++)
                {
                    writeBytes(reinterpret_cast<const std::uint8_t*>(emptySector), 4096);
                    sectorFree.push_back(false);
                }
                sizeDelta += 4096 * i2;
                write(k1, bytes, k);
                setOffset(i, j, k1 << 8 | i2);
            }
        }
        setChunkTimestamp(i, j, currentTimestampSeconds());
    }
    catch (const std::ios_base::failure&)
    {
        std::fprintf(stderr, "java.io.IOException (RegionFile write)\n");
    }
}

void RegionFile::write(int i, const std::uint8_t* bytes, int j)
{
    seekFile(static_cast<std::int64_t>(i) * 4096);
    writeInt(j + 1);
    writeByte(2);
    writeBytes(bytes, static_cast<std::size_t>(j));
}

bool RegionFile::outOfBounds(int i, int j)
{
    return i < 0 || i >= 32 || j < 0 || j >= 32;
}

int RegionFile::getOffset(int i, int j)
{
    return offsets[i + j * 32];
}

bool RegionFile::isChunkSaved(int i, int j)
{
    return getOffset(i, j) != 0;
}

void RegionFile::setOffset(int i, int j, int k)
{
    if (readOnly)
    {
        return;
    }
    offsets[i + j * 32] = k;
    seekFile((i + j * 32) * 4);
    writeInt(k);
}

void RegionFile::setChunkTimestamp(int i, int j, int k)
{
    if (readOnly)
    {
        return;
    }
    chunkTimestamps[i + j * 32] = k;
    seekFile(4096 + (i + j * 32) * 4);
    writeInt(k);
}

void RegionFile::close()
{
    dataFile.close();
}

void RegionFile::openRw(const std::filesystem::path& p)
{
    std::error_code ec;
    if (!std::filesystem::exists(p, ec))
    {
        std::ofstream create(p, std::ios::binary);
    }
    dataFile.open(p, std::ios::in | std::ios::out | std::ios::binary);
    if (!dataFile.is_open())
    {
        dataFile.clear();
        dataFile.open(p, std::ios::in | std::ios::binary);
        if (dataFile.is_open())
        {
            readOnly = true;
            RevisionEngine::platform::logMessage("[region] %s opened read-only\n", p.string().c_str());
            return;
        }
        RevisionEngine::platform::logMessage("[region] cannot open %s\n", p.string().c_str());
        throw std::ios_base::failure("cannot open file");
    }
}

void RegionFile::seekFile(std::int64_t pos)
{
    dataFile.clear();
    if (!readOnly)
    {
        dataFile.flush();
    }
    dataFile.seekg(static_cast<std::streamoff>(pos));
    if (!readOnly)
    {
        dataFile.seekp(static_cast<std::streamoff>(pos));
    }
    if (!dataFile.good())
    {
        throw std::ios_base::failure("seek failed");
    }
}

std::int64_t RegionFile::fileLength()
{
    if (!readOnly)
    {
        dataFile.flush();
    }
    std::error_code ec;
    std::uintmax_t sz = std::filesystem::file_size(fileName, ec);
    if (ec)
    {
        throw std::ios_base::failure("file_size failed");
    }
    return static_cast<std::int64_t>(sz);
}

std::int32_t RegionFile::readInt()
{
    std::uint8_t b[4];
    dataFile.read(reinterpret_cast<char*>(b), 4);
    if (dataFile.gcount() < 4)
    {
        dataFile.clear();
        throw std::ios_base::failure("EOF");
    }
    std::uint32_t v = (std::uint32_t(b[0]) << 24) | (std::uint32_t(b[1]) << 16) | (std::uint32_t(b[2]) << 8) | std::uint32_t(b[3]);
    return static_cast<std::int32_t>(v);
}

std::int8_t RegionFile::readByte()
{
    std::uint8_t b;
    dataFile.read(reinterpret_cast<char*>(&b), 1);
    if (dataFile.gcount() < 1)
    {
        dataFile.clear();
        throw std::ios_base::failure("EOF");
    }
    return static_cast<std::int8_t>(b);
}

std::streamsize RegionFile::readBytes(std::uint8_t* data, std::size_t n)
{
    dataFile.read(reinterpret_cast<char*>(data), static_cast<std::streamsize>(n));
    std::streamsize got = dataFile.gcount();
    if (got < static_cast<std::streamsize>(n))
    {
        dataFile.clear();
    }
    return got;
}

void RegionFile::writeInt(std::int32_t v)
{
    std::uint32_t u = static_cast<std::uint32_t>(v);
    std::uint8_t b[4] = {std::uint8_t(u >> 24), std::uint8_t(u >> 16), std::uint8_t(u >> 8), std::uint8_t(u)};
    dataFile.write(reinterpret_cast<const char*>(b), 4);
    if (!dataFile.good())
    {
        dataFile.clear();
        throw std::ios_base::failure("write failed");
    }
}

void RegionFile::writeByte(std::int32_t v)
{
    std::uint8_t b = static_cast<std::uint8_t>(v & 0xff);
    dataFile.write(reinterpret_cast<const char*>(&b), 1);
    if (!dataFile.good())
    {
        dataFile.clear();
        throw std::ios_base::failure("write failed");
    }
}

void RegionFile::writeBytes(const std::uint8_t* data, std::size_t n)
{
    dataFile.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(n));
    if (!dataFile.good())
    {
        dataFile.clear();
        throw std::ios_base::failure("write failed");
    }
}

int RegionFile::indexOfTrue()
{
    for (int i = 0; i < static_cast<int>(sectorFree.size()); i++)
    {
        if (sectorFree[i])
        {
            return i;
        }
    }
    return -1;
}

} // namespace RevisionEngine
