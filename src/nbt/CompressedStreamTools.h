#pragma once

#include <cstdint>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace RevisionEngine::nbt
{

class NBTTagCompound;

// Reads and writes gzip-compressed NBT data.
class CompressedStreamTools
{
public:
    static NBTTagCompound* loadGzippedCompoundFromInputStream(std::istream& in);
    static void writeGzippedCompoundToOutputStream(const NBTTagCompound& tag, std::ostream& out);
    static NBTTagCompound* loadMapFromByteArray(const std::vector<std::uint8_t>& data);
    static std::vector<std::uint8_t> writeMapToByteArray(const NBTTagCompound& tag);
    static void saveMapToFileWithBackup(const NBTTagCompound& tag, const std::string& path);
    static void saveMapToFile(const NBTTagCompound& tag, const std::string& path);
    static NBTTagCompound* writeMapToFileUncompressed(const std::string& path);
    static NBTTagCompound* read(std::istream& in);
    static void writeTo(const NBTTagCompound& tag, std::ostream& out);
};

} // namespace RevisionEngine::nbt
