#include "nbt/NBTTagInt.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagInt::NBTTagInt(const std::string& key) : NBTBase(key)
{
}

NBTTagInt::NBTTagInt(const std::string& key, std::int32_t value) : NBTBase(key), intValue(value)
{
}

void NBTTagInt::writeTagContents(std::ostream& out) const
{
    io::writeInt(out, intValue);
}

void NBTTagInt::readTagContents(std::istream& in)
{
    intValue = io::readInt(in);
}

std::int8_t NBTTagInt::getType() const
{
    return 3;
}

std::string NBTTagInt::toString() const
{
    return io::valueToString(intValue);
}

bool NBTTagInt::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return intValue == static_cast<const NBTTagInt&>(other).intValue;
}

NBTBase* NBTTagInt::cloneTag() const
{
    return new NBTTagInt(getKey(), intValue);
}

} // namespace RevisionEngine::nbt
