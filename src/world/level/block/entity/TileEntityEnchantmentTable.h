#pragma once

#include "world/level/block/entity/TileEntity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Enchantment table tile entity that animates the book.
class TileEntityEnchantmentTable : public TileEntity
{
public:
    int field_40068_a = 0;
    float field_40063_b = 0.0f;
    float field_40065_c = 0.0f;
    float field_40061_d = 0.0f;
    float field_40062_e = 0.0f;
    float field_40059_f = 0.0f;
    float field_40060_g = 0.0f;
    float field_40069_h = 0.0f;
    float field_40067_p = 0.0f;
    float field_40066_q = 0.0f;

    TileEntityEnchantmentTable();

    void updateEntity() override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    static RevisionEngine::util::Random* field_40064_r;
};

} // namespace RevisionEngine

