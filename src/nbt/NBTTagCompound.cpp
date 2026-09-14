#include "nbt/NBTTagCompound.h"

#include "nbt/NBTIO.h"
#include "nbt/NBTTagByte.h"
#include "nbt/NBTTagByteArray.h"
#include "nbt/NBTTagDouble.h"
#include "nbt/NBTTagFloat.h"
#include "nbt/NBTTagInt.h"
#include "nbt/NBTTagList.h"
#include "nbt/NBTTagLong.h"
#include "nbt/NBTTagShort.h"
#include "nbt/NBTTagString.h"

namespace RevisionEngine::nbt
{

NBTTagCompound::NBTTagCompound() : NBTBase("")
{
}

NBTTagCompound::NBTTagCompound(const std::string& key) : NBTBase(key)
{
}

NBTTagCompound::~NBTTagCompound()
{
    clearTags();
}

NBTTagCompound::TagMap::iterator NBTTagCompound::find(const std::string& key)
{
    for (auto it = tagMap.begin(); it != tagMap.end(); ++it)
    {
        if (it->first == key)
        {
            return it;
        }
    }
    return tagMap.end();
}

NBTTagCompound::TagMap::const_iterator NBTTagCompound::find(const std::string& key) const
{
    for (auto it = tagMap.begin(); it != tagMap.end(); ++it)
    {
        if (it->first == key)
        {
            return it;
        }
    }
    return tagMap.end();
}

void NBTTagCompound::clearTags()
{
    for (const auto& entry : tagMap)
    {
        delete entry.second;
    }
    tagMap.clear();
}

void NBTTagCompound::writeTagContents(std::ostream& out) const
{
    for (const auto& entry : tagMap)
    {
        NBTBase::writeTag(*entry.second, out);
    }
    io::writeByte(out, 0);
}

void NBTTagCompound::readTagContents(std::istream& in)
{
    clearTags();
    for (;;)
    {
        NBTBase* tag = NBTBase::readTag(in);
        if (tag->getType() == 0)
        {
            delete tag;
            return;
        }
        const std::string key = tag->getKey();
        const auto it = find(key);
        if (it != tagMap.end())
        {
            delete it->second;
            it->second = tag;
        }
        else
        {
            tagMap.emplace_back(key, tag);
        }
    }
}

std::int8_t NBTTagCompound::getType() const
{
    return 10;
}

std::string NBTTagCompound::toString() const
{
    return std::to_string(tagMap.size()) + " entries";
}

bool NBTTagCompound::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    const NBTTagCompound& compound = static_cast<const NBTTagCompound&>(other);
    if (tagMap.size() != compound.tagMap.size())
    {
        return false;
    }
    for (const auto& entry : tagMap)
    {
        const auto it = compound.find(entry.first);
        if (it == compound.tagMap.end())
        {
            return false;
        }
        if (!entry.second->equals(*it->second))
        {
            return false;
        }
    }
    return true;
}

NBTBase* NBTTagCompound::cloneTag() const
{
    NBTTagCompound* compound = new NBTTagCompound(getKey());
    for (const auto& entry : tagMap)
    {
        compound->setTag(entry.first, entry.second->cloneTag());
    }
    return compound;
}

std::vector<NBTBase*> NBTTagCompound::getTags() const
{
    std::vector<NBTBase*> tags;
    tags.reserve(tagMap.size());
    for (const auto& entry : tagMap)
    {
        tags.push_back(entry.second);
    }
    return tags;
}

void NBTTagCompound::put(const std::string& key, NBTBase* tag)
{
    const auto it = find(key);
    if (it != tagMap.end())
    {
        if (it->second != tag)
        {
            delete it->second;
        }
        it->second = tag;
    }
    else
    {
        tagMap.emplace_back(key, tag);
    }
}

void NBTTagCompound::setTag(const std::string& key, NBTBase* tag)
{
    put(key, tag->setKey(key));
}

void NBTTagCompound::setByte(const std::string& key, std::int8_t value)
{
    put(key, new NBTTagByte(key, value));
}

void NBTTagCompound::setShort(const std::string& key, std::int16_t value)
{
    put(key, new NBTTagShort(key, value));
}

void NBTTagCompound::setInteger(const std::string& key, std::int32_t value)
{
    put(key, new NBTTagInt(key, value));
}

void NBTTagCompound::setLong(const std::string& key, std::int64_t value)
{
    put(key, new NBTTagLong(key, value));
}

void NBTTagCompound::setFloat(const std::string& key, float value)
{
    put(key, new NBTTagFloat(key, value));
}

void NBTTagCompound::setDouble(const std::string& key, double value)
{
    put(key, new NBTTagDouble(key, value));
}

void NBTTagCompound::setString(const std::string& key, const std::string& value)
{
    put(key, new NBTTagString(key, value));
}

void NBTTagCompound::setByteArray(const std::string& key, std::vector<std::uint8_t> value)
{
    put(key, new NBTTagByteArray(key, std::move(value)));
}

void NBTTagCompound::setCompoundTag(const std::string& key, NBTTagCompound* tag)
{
    put(key, tag->setKey(key));
}

void NBTTagCompound::setBoolean(const std::string& key, bool value)
{
    setByte(key, static_cast<std::int8_t>(value ? 1 : 0));
}

NBTBase* NBTTagCompound::getTag(const std::string& key) const
{
    const auto it = find(key);
    return it == tagMap.end() ? nullptr : it->second;
}

bool NBTTagCompound::hasKey(const std::string& key) const
{
    return find(key) != tagMap.end();
}

std::int8_t NBTTagCompound::getByte(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0;
    }
    return dynamic_cast<const NBTTagByte&>(*it->second).byteValue;
}

std::int16_t NBTTagCompound::getShort(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0;
    }
    return dynamic_cast<const NBTTagShort&>(*it->second).shortValue;
}

std::int32_t NBTTagCompound::getInteger(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0;
    }
    return dynamic_cast<const NBTTagInt&>(*it->second).intValue;
}

std::int64_t NBTTagCompound::getLong(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0;
    }
    return dynamic_cast<const NBTTagLong&>(*it->second).longValue;
}

float NBTTagCompound::getFloat(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0.0f;
    }
    return dynamic_cast<const NBTTagFloat&>(*it->second).floatValue;
}

double NBTTagCompound::getDouble(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return 0.0;
    }
    return dynamic_cast<const NBTTagDouble&>(*it->second).doubleValue;
}

std::string NBTTagCompound::getString(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return "";
    }
    return dynamic_cast<const NBTTagString&>(*it->second).stringValue;
}

std::vector<std::uint8_t> NBTTagCompound::getByteArray(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return {};
    }
    return dynamic_cast<const NBTTagByteArray&>(*it->second).byteArray;
}

NBTTagCompound* NBTTagCompound::getCompoundTag(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return new NBTTagCompound(key);
    }
    return &dynamic_cast<NBTTagCompound&>(*it->second);
}

NBTTagList* NBTTagCompound::getTagList(const std::string& key) const
{
    const auto it = find(key);
    if (it == tagMap.end())
    {
        return new NBTTagList(key);
    }
    return &dynamic_cast<NBTTagList&>(*it->second);
}

bool NBTTagCompound::getBoolean(const std::string& key) const
{
    return getByte(key) != 0;
}

} // namespace RevisionEngine::nbt
