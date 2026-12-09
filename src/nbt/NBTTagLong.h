#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>

namespace RevisionEngine::nbt
{

// NBT tag holding a 64-bit integer.
class NBTTagLong : public NBTBase
{
public:
    std::int64_t longValue = 0;

    explicit NBTTagLong(const std::string& key);
    NBTTagLong(const std::string& key, std::int64_t value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
