#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>

namespace RevisionEngine::nbt
{

// NBT tag holding a signed byte.
class NBTTagByte : public NBTBase
{
public:
    std::int8_t byteValue = 0;

    explicit NBTTagByte(const std::string& key);
    NBTTagByte(const std::string& key, std::int8_t value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
