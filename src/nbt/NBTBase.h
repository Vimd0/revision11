#pragma once

#include <cstdint>
#include <istream>
#include <ostream>
#include <string>

namespace RevisionEngine::nbt
{

// Base class for all named NBT tags.
class NBTBase
{
public:
    virtual ~NBTBase() = default;

    virtual void writeTagContents(std::ostream& out) const = 0;
    virtual void readTagContents(std::istream& in) = 0;
    virtual std::int8_t getType() const = 0;

    explicit NBTBase(const std::string& key);
    NBTBase(const NBTBase&) = delete;
    NBTBase& operator=(const NBTBase&) = delete;

    virtual bool equals(const NBTBase& other) const;
    NBTBase* setKey(const std::string& key);
    const std::string& getKey() const;

    static NBTBase* readTag(std::istream& in);
    static void writeTag(const NBTBase& tag, std::ostream& out);
    static NBTBase* createTagOfType(std::int8_t type, const std::string& key);
    static const char* getTagName(std::int8_t type);

    virtual NBTBase* cloneTag() const = 0;
    virtual std::string toString() const = 0;

protected:
    std::string tagKey;
};

} // namespace RevisionEngine::nbt
