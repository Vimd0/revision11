#include "nbt/NBTTagFloat.h"

#include "nbt/NBTIO.h"

namespace RevisionEngine::nbt
{

NBTTagFloat::NBTTagFloat(const std::string& key) : NBTBase(key)
{
}

NBTTagFloat::NBTTagFloat(const std::string& key, float value) : NBTBase(key) , floatValue(value)
{
}

void NBTTagFloat::writeTagContents(std::ostream& out) const
{
    io::writeFloat(out, floatValue);
}

void NBTTagFloat::readTagContents(std::istream& in)
{
    floatValue = io::readFloat(in);
}

std::int8_t NBTTagFloat::getType() const
{
    return 5;
}

std::string NBTTagFloat::toString() const
{
    return io::valueToString(floatValue);
}

bool NBTTagFloat::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return floatValue == static_cast<const NBTTagFloat&>(other).floatValue;
}

NBTBase* NBTTagFloat::cloneTag() const
{
    return new NBTTagFloat(getKey(), floatValue);
}

} // namespace RevisionEngine::nbt
