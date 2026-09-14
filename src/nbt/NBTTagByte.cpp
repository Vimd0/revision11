#include "nbt/NBTTagByte.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagByte::NBTTagByte(const std::string& key) : NBTBase(key)
{
}

NBTTagByte::NBTTagByte(const std::string& key, std::int8_t value) : NBTBase(key), byteValue(value)
{
}

void NBTTagByte::writeTagContents(std::ostream& out) const
{
    io::writeByte(out, byteValue);
}

void NBTTagByte::readTagContents(std::istream& in)
{
    byteValue = io::readByte(in);
}

std::int8_t NBTTagByte::getType() const
{
    return 1;
}

std::string NBTTagByte::toString() const
{
    return io::valueToString(byteValue);
}

bool NBTTagByte::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return byteValue == static_cast<const NBTTagByte&>(other).byteValue;
}

NBTBase* NBTTagByte::cloneTag() const
{
    return new NBTTagByte(getKey(), byteValue);
}

} // namespace RevisionEngine::nbt
