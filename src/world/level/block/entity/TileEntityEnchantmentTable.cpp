#include "world/level/block/entity/TileEntityEnchantmentTable.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "util/Random.h"
#include "nbt/NBTTagCompound.h"

#include <cmath>

namespace RevisionEngine
{

RevisionEngine::util::Random* TileEntityEnchantmentTable::field_40064_r = new RevisionEngine::util::Random();

TileEntityEnchantmentTable::TileEntityEnchantmentTable()
{
}

void TileEntityEnchantmentTable::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "EnchantTable");
    TileEntity::writeToNBT(nbttagcompound);
}

void TileEntityEnchantmentTable::updateEntity()
{
    TileEntity::updateEntity();
    field_40060_g = field_40059_f;
    field_40067_p = field_40069_h;
    EntityPlayer* entityplayer = worldObj->getClosestPlayer(static_cast<double>(static_cast<float>(xCoord) + 0.5f), static_cast<double>(static_cast<float>(yCoord) + 0.5f), static_cast<double>(static_cast<float>(zCoord) + 0.5f), 3.0);
    if (entityplayer != nullptr)
    {
        double d = entityplayer->posX - static_cast<double>(static_cast<float>(xCoord) + 0.5f);
        double d1 = entityplayer->posZ - static_cast<double>(static_cast<float>(zCoord) + 0.5f);
        field_40066_q = static_cast<float>(std::atan2(d1, d));
        field_40059_f += 0.1f;
        if (field_40059_f < 0.5f || field_40064_r->nextInt(40) == 0)
        {
            float f3 = field_40061_d;
            do
            {
                field_40061_d += static_cast<float>(field_40064_r->nextInt(4)) - static_cast<float>(field_40064_r->nextInt(4));
            }
            while (f3 == field_40061_d);
        }
    }
    else
    {
        field_40066_q += 0.02f;
        field_40059_f -= 0.1f;
    }
    while (field_40069_h >= 3.141593f)
    {
        field_40069_h -= 6.283185f;
    }
    while (field_40069_h < -3.141593f)
    {
        field_40069_h += 6.283185f;
    }
    while (field_40066_q >= 3.141593f)
    {
        field_40066_q -= 6.283185f;
    }
    while (field_40066_q < -3.141593f)
    {
        field_40066_q += 6.283185f;
    }
    float f;
    for (f = field_40066_q - field_40069_h; f >= 3.141593f; f -= 6.283185f)
    {
    }
    while (f < -3.141593f)
    {
        f += 6.283185f;
    }
    field_40069_h += f * 0.4f;
    if (field_40059_f < 0.0f)
    {
        field_40059_f = 0.0f;
    }
    if (field_40059_f > 1.0f)
    {
        field_40059_f = 1.0f;
    }
    field_40068_a++;
    field_40065_c = field_40063_b;
    float f1 = (field_40061_d - field_40063_b) * 0.4f;
    float f2 = 0.2f;
    if (f1 < -f2)
    {
        f1 = -f2;
    }
    if (f1 > f2)
    {
        f1 = f2;
    }
    field_40062_e += (f1 - field_40062_e) * 0.9f;
    field_40063_b = field_40063_b + field_40062_e;
}

} // namespace RevisionEngine

