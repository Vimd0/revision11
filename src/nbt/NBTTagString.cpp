#include "nbt/NBTTagString.h"

#include "nbt/NBTIO.h"

#include <stdexcept>

namespace RevisionEngine::nbt
{

NBTTagString::NBTTagString(const std::string& key) : NBTBase(key)
{
}

NBTTagString::NBTTagString(const std::string& key, const char* value) : NBTBase(key)
{
    if (value == nullptr)
    {
        throw std::invalid_argument("Empty string not allowed");
    }
    stringValue = value;
}

NBTTagString::NBTTagString(const std::string& key, std::string value) : NBTBase(key), stringValue(std::move(value))
{
}

void NBTTagString::writeTagContents(std::ostream& out) const
{
    io::writeUTF(out, stringValue);
}

void NBTTagString::readTagContents(std::istream& in)
{
    stringValue = io::readUTF(in);
}

std::int8_t NBTTagString::getType() const
{
    return 8;
}

std::string NBTTagString::toString() const
{
    return stringValue;
}

bool NBTTagString::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    return stringValue == static_cast<const NBTTagString&>(other).stringValue;
}

NBTBase* NBTTagString::cloneTag() const
{
    return new NBTTagString(getKey(), stringValue);
}

} // namespace RevisionEngine::nbt
