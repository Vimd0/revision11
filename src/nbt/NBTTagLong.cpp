#include "nbt/NBTTagLong.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagLong::NBTTagLong(const std::string& key) : NBTBase(key)
{
}

NBTTagLong::NBTTagLong(const std::string& key, std::int64_t value) : NBTBase(key), longValue(value)
{
}

void NBTTagLong::writeTagContents(std::ostream& out) const
{
    io::writeLong(out, longValue);
}

void NBTTagLong::readTagContents(std::istream& in)
{
    longValue = io::readLong(in);
}

std::int8_t NBTTagLong::getType() const
{
    return 4;
}

std::string NBTTagLong::toString() const
{
    return io::valueToString(longValue);
}

bool NBTTagLong::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return longValue == static_cast<const NBTTagLong&>(other).longValue;
}

NBTBase* NBTTagLong::cloneTag() const
{
    return new NBTTagLong(getKey(), longValue);
}

} // namespace RevisionEngine::nbt
