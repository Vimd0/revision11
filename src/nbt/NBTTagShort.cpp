#include "nbt/NBTTagShort.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagShort::NBTTagShort(const std::string& key) : NBTBase(key)
{
}

NBTTagShort::NBTTagShort(const std::string& key, std::int16_t value) : NBTBase(key), shortValue(value)
{
}

void NBTTagShort::writeTagContents(std::ostream& out) const
{
    io::writeShort(out, shortValue);
}

void NBTTagShort::readTagContents(std::istream& in)
{
    shortValue = io::readShort(in);
}

std::int8_t NBTTagShort::getType() const
{
    return 2;
}

std::string NBTTagShort::toString() const
{
    return io::valueToString(shortValue);
}

bool NBTTagShort::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return shortValue == static_cast<const NBTTagShort&>(other).shortValue;
}

NBTBase* NBTTagShort::cloneTag() const
{
    return new NBTTagShort(getKey(), shortValue);
}

} // namespace RevisionEngine::nbt
