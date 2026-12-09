#pragma once

#include "nbt/NBTBase.h"

namespace RevisionEngine::nbt
{

// NBT tag that marks the end of a compound.
class NBTTagEnd : public NBTBase
{
public:
    NBTTagEnd();

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    NBTBase* cloneTag() const override;
    bool equals(const NBTBase& other) const override;
};

} // namespace RevisionEngine::nbt
