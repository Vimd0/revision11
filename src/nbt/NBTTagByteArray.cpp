#include "nbt/NBTTagByteArray.h"

#include "nbt/NBTIO.h"

#include <ios>

namespace RevisionEngine::nbt
{

NBTTagByteArray::NBTTagByteArray(const std::string& key) : NBTBase(key)
{
}

NBTTagByteArray::NBTTagByteArray(const std::string& key, std::vector<std::uint8_t> value) : NBTBase(key), byteArray(std::move(value))
{
}

void NBTTagByteArray::writeTagContents(std::ostream& out) const
{
    io::writeInt(out, static_cast<std::int32_t>(byteArray.size()));
    io::writeBytes(out, byteArray.data(), byteArray.size());
}

void NBTTagByteArray::readTagContents(std::istream& in)
{
    const std::int32_t count = io::readInt(in);
    // A corrupt or foreign file can declare any array length.
    constexpr std::int32_t MAX_BYTE_ARRAY_LENGTH = 16 * 1024 * 1024;
    if (count < 0 || count > MAX_BYTE_ARRAY_LENGTH)
    {
        byteArray.clear();
        in.setstate(std::ios::failbit);
        return;
    }
    byteArray.assign(static_cast<std::size_t>(count), 0);
    io::readFully(in, byteArray.data(), byteArray.size());
}

std::int8_t NBTTagByteArray::getType() const
{
    return 7;
}

std::string NBTTagByteArray::toString() const
{
    return "[" + std::to_string(byteArray.size()) + " bytes]";
}

bool NBTTagByteArray::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return byteArray == static_cast<const NBTTagByteArray&>(other).byteArray;
}

NBTBase* NBTTagByteArray::cloneTag() const
{
    return new NBTTagByteArray(getKey(), byteArray);
}

} // namespace RevisionEngine::nbt
