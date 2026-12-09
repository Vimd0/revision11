#include "network/packet/Packet51MapChunk.h"

#include "network/NetHandler.h"

#include <zlib/zlib.h>

#include <cstring>

namespace RevisionEngine
{

Packet51MapChunk::Packet51MapChunk() : chunkSize(0), compressedSize(0)
{
    isChunkDataPacket = true;
}

void Packet51MapChunk::readPacketData(DataInputBuffer& datainputstream)
{
    xPosition = datainputstream.readInt();
    yPosition = datainputstream.readShort();
    zPosition = datainputstream.readInt();
    xSize = datainputstream.readByteOrEof() + 1;
    ySize = datainputstream.readByteOrEof() + 1;
    zSize = datainputstream.readByteOrEof() + 1;
    chunkSize = datainputstream.readInt();
    const std::vector<std::uint8_t> compressed = datainputstream.readBytes(chunkSize);

    const std::size_t capacity = static_cast<std::size_t>(xSize * ySize * zSize * 5) / 2;
    chunk.assign(capacity, 0);

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    if (inflateInit2(&stream, -MAX_WBITS) != Z_OK)
    {
        throw std::runtime_error("Packet51MapChunk: failed to initialize inflater");
    }

    std::size_t written = 0;
    stream.next_in = const_cast<Bytef*>(compressed.data());
    stream.avail_in = static_cast<uInt>(compressed.size());
    stream.next_out = chunk.data();
    stream.avail_out = static_cast<uInt>(capacity);
    const int result = inflate(&stream, Z_NO_FLUSH);
    written = capacity - stream.avail_out;
    const std::string error = stream.msg == nullptr ? "" : stream.msg;
    inflateEnd(&stream);
    if (result != Z_STREAM_END)
    {
        throw std::runtime_error("Bad compressed data format" + (error.empty() ? "" : ": " + error));
    }
    (void)written;

    const int biomeCount = datainputstream.readInt();
    if (biomeCount < 0 || biomeCount > 65536)
    {
        throw std::runtime_error("Packet51MapChunk: bad biome count " + std::to_string(biomeCount));
    }
    if (biomeCount > 0)
    {
        biomes = datainputstream.readBytes(biomeCount);
    }
}

void Packet51MapChunk::writePacketData(DataOutputBuffer& dataoutputstream)
{
    dataoutputstream.writeInt(xPosition);
    dataoutputstream.writeShort(yPosition);
    dataoutputstream.writeInt(zPosition);
    dataoutputstream.writeByte(xSize - 1);
    dataoutputstream.writeByte(ySize - 1);
    dataoutputstream.writeByte(zSize - 1);

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    if (deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    {
        throw std::runtime_error("Packet51MapChunk: failed to initialize deflater");
    }

    std::vector<std::uint8_t> compressed;
    std::size_t inLen = chunk.size();
    if (chunkSize > 0 && chunkSize < static_cast<int>(inLen))
    {
        inLen = static_cast<std::size_t>(chunkSize);
    }
    const std::size_t chunkStep = 65536;
    stream.next_in = const_cast<Bytef*>(chunk.data());
    stream.avail_in = static_cast<uInt>(inLen);
    int result = Z_OK;
    do
    {
        const std::size_t old = compressed.size();
        compressed.resize(old + chunkStep);
        stream.next_out = compressed.data() + old;
        stream.avail_out = static_cast<uInt>(chunkStep);
        result = deflate(&stream, Z_FINISH);
        compressed.resize(old + (chunkStep - stream.avail_out));
    } while (result == Z_OK);

    const std::string error = stream.msg == nullptr ? "" : stream.msg;
    deflateEnd(&stream);
    if (result != Z_STREAM_END)
    {
        throw std::runtime_error("Packet51MapChunk: compression failed (" + error + ")");
    }

    chunkSize = static_cast<int>(compressed.size());
    compressedSize = chunkSize;
    dataoutputstream.writeInt(chunkSize);
    dataoutputstream.writeBytes(compressed.data(), compressed.size());
    dataoutputstream.writeInt(static_cast<int>(biomes.size()));
    if (!biomes.empty())
    {
        dataoutputstream.writeBytes(biomes.data(), biomes.size());
    }
}

void Packet51MapChunk::processPacket(NetHandler* nethandler)
{
    nethandler->handleMapChunk(this);
}

int Packet51MapChunk::getPacketSize()
{
    return 17 + (compressedSize > 0 ? compressedSize : 0) + 4 + static_cast<int>(biomes.size());
}

} // namespace RevisionEngine