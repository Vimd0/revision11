#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace RevisionEngine::nbt
{

class NBTTagList;

// NBT tag holding named child tags.
class NBTTagCompound : public NBTBase
{
public:
    NBTTagCompound();
    explicit NBTTagCompound(const std::string& key);
    ~NBTTagCompound() override;

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;

    std::vector<NBTBase*> getTags() const;

    void setTag(const std::string& key, NBTBase* tag);
    void setByte(const std::string& key, std::int8_t value);
    void setShort(const std::string& key, std::int16_t value);
    void setInteger(const std::string& key, std::int32_t value);
    void setLong(const std::string& key, std::int64_t value);
    void setFloat(const std::string& key, float value);
    void setDouble(const std::string& key, double value);
    void setString(const std::string& key, const std::string& value);
    void setByteArray(const std::string& key, std::vector<std::uint8_t> value);
    void setCompoundTag(const std::string& key, NBTTagCompound* tag);
    void setBoolean(const std::string& key, bool value);

    NBTBase* getTag(const std::string& key) const;
    bool hasKey(const std::string& key) const;

    std::int8_t getByte(const std::string& key) const;
    std::int16_t getShort(const std::string& key) const;
    std::int32_t getInteger(const std::string& key) const;
    std::int64_t getLong(const std::string& key) const;
    float getFloat(const std::string& key) const;
    double getDouble(const std::string& key) const;
    std::string getString(const std::string& key) const;
    std::vector<std::uint8_t> getByteArray(const std::string& key) const;
    NBTTagCompound* getCompoundTag(const std::string& key) const;
    NBTTagList* getTagList(const std::string& key) const;
    bool getBoolean(const std::string& key) const;

private:
    using TagMap = std::vector<std::pair<std::string, NBTBase*>>;
    TagMap::iterator find(const std::string& key);
    TagMap::const_iterator find(const std::string& key) const;
    void put(const std::string& key, NBTBase* tag);
    void clearTags();

    TagMap tagMap;
};

} // namespace RevisionEngine::nbt
