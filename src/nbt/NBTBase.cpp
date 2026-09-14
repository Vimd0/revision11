#include "nbt/NBTBase.h"

#include "nbt/NBTIO.h"
#include "nbt/NBTTagByte.h"
#include "nbt/NBTTagByteArray.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagDouble.h"
#include "nbt/NBTTagEnd.h"
#include "nbt/NBTTagFloat.h"
#include "nbt/NBTTagInt.h"
#include "nbt/NBTTagList.h"
#include "nbt/NBTTagLong.h"
#include "nbt/NBTTagShort.h"
#include "nbt/NBTTagString.h"

#include <stdexcept>

namespace RevisionEngine::nbt
{

NBTBase::NBTBase(const std::string& key) : tagKey(key)
{
}

bool NBTBase::equals(const NBTBase& other) const
{
    if (getType() != other.getType())
    {
        return false;
    }
    return tagKey == other.tagKey;
}

NBTBase* NBTBase::setKey(const std::string& key)
{
    tagKey = key;
    return this;
}

const std::string& NBTBase::getKey() const
{
    return tagKey;
}

NBTBase* NBTBase::readTag(std::istream& in)
{
    const std::int8_t type = io::readByte(in);
    if (type == 0)
    {
        return new NBTTagEnd();
    }
    const std::string tagKey = io::readUTF(in);
    NBTBase* tag = createTagOfType(type, tagKey);
    if (tag == nullptr)
    {
        throw std::invalid_argument("NBT: invalid tag type " + std::to_string(type));
    }
    tag->readTagContents(in);
    return tag;
}

void NBTBase::writeTag(const NBTBase& tag, std::ostream& out)
{
    io::writeByte(out, tag.getType());
    if (tag.getType() == 0)
    {
        return;
    }
    io::writeUTF(out, tag.getKey());
    tag.writeTagContents(out);
}

NBTBase* NBTBase::createTagOfType(std::int8_t type, const std::string& key)
{
    switch (type)
    {
        case 0:
            return new NBTTagEnd();
        case 1:
            return new NBTTagByte(key);
        case 2:
            return new NBTTagShort(key);
        case 3:
            return new NBTTagInt(key);
        case 4:
            return new NBTTagLong(key);
        case 5:
            return new NBTTagFloat(key);
        case 6:
            return new NBTTagDouble(key);
        case 7:
            return new NBTTagByteArray(key);
        case 8:
            return new NBTTagString(key);
        case 9:
            return new NBTTagList(key);
        case 10:
            return new NBTTagCompound(key);
        default:
            return nullptr;
    }
}

const char* NBTBase::getTagName(std::int8_t type)
{
    switch (type)
    {
        case 0:
            return "TAG_End";
        case 1:
            return "TAG_Byte";
        case 2:
            return "TAG_Short";
        case 3:
            return "TAG_Int";
        case 4:
            return "TAG_Long";
        case 5:
            return "TAG_Float";
        case 6:
            return "TAG_Double";
        case 7:
            return "TAG_Byte_Array";
        case 8:
            return "TAG_String";
        case 9:
            return "TAG_List";
        case 10:
            return "TAG_Compound";
        default:
            return "UNKNOWN";
    }
}

} // namespace RevisionEngine::nbt
