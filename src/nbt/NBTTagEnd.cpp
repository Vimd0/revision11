#include "nbt/NBTTagEnd.h"

namespace RevisionEngine::nbt
{

NBTTagEnd::NBTTagEnd() : NBTBase("")
{
}

void NBTTagEnd::writeTagContents(std::ostream&) const
{
}

void NBTTagEnd::readTagContents(std::istream&)
{
}

std::int8_t NBTTagEnd::getType() const
{
    return 0;
}

std::string NBTTagEnd::toString() const
{
    return "END";
}

NBTBase* NBTTagEnd::cloneTag() const
{
    return new NBTTagEnd();
}

bool NBTTagEnd::equals(const NBTBase& other) const
{
    return NBTBase::equals(other);
}

} // namespace RevisionEngine::nbt
