#pragma once

#include "tileentity/TileEntity.h"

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

class TileEntityEnchantmentTable : public TileEntity
{
public:
    int field_40068_a;
    float field_40063_b;
    float field_40065_c;
    float field_40061_d;
    float field_40062_e;
    float field_40059_f;
    float field_40060_g;
    float field_40069_h;
    float field_40067_p;
    float field_40066_q;

    TileEntityEnchantmentTable();

    void updateEntity() override;
    void writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;

private:
    static RevisionEngine::util::Random* field_40064_r;
};

} // namespace RevisionEngine

