#include "nbt/NBTTagDouble.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagDouble::NBTTagDouble(const std::string& key) : NBTBase(key)
{
}

NBTTagDouble::NBTTagDouble(const std::string& key, double value) : NBTBase(key), doubleValue(value)
{
}

void NBTTagDouble::writeTagContents(std::ostream& out) const
{
    io::writeDouble(out, doubleValue);
}

void NBTTagDouble::readTagContents(std::istream& in)
{
    doubleValue = io::readDouble(in);
}

std::int8_t NBTTagDouble::getType() const
{
    return 6;
}

std::string NBTTagDouble::toString() const
{
    return io::valueToString(doubleValue);
}

bool NBTTagDouble::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return doubleValue == static_cast<const NBTTagDouble&>(other).doubleValue;
}

NBTBase* NBTTagDouble::cloneTag() const
{
    return new NBTTagDouble(getKey(), doubleValue);
}

} // namespace RevisionEngine::nbt
