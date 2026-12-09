#pragma once

#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

// Player abilities such as flying and invulnerability.
class PlayerCapabilities
{
public:
    bool disableDamage;
    bool isFlying;
    bool allowFlying;
    bool depleteBuckets;
    bool allowEdit; // Java 1.5.2 PlayerCapabilities.allowEdit. Adventure mode would take use of this

    PlayerCapabilities() : disableDamage(false), isFlying(false), allowFlying(false), depleteBuckets(false), allowEdit(true)
    {
    }

    void writeCapabilitiesToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
    {
        RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
        nbttagcompound1->setBoolean("invulnerable", disableDamage);
        nbttagcompound1->setBoolean("flying", isFlying);
        nbttagcompound1->setBoolean("mayfly", allowFlying);
        nbttagcompound1->setBoolean("instabuild", depleteBuckets);
        nbttagcompound1->setBoolean("mayBuild", allowEdit);
        nbttagcompound->setTag("abilities", nbttagcompound1);
    }

    void readCapabilitiesFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
    {
        if (nbttagcompound->hasKey("abilities"))
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = nbttagcompound->getCompoundTag("abilities");
            disableDamage = nbttagcompound1->getBoolean("invulnerable");
            isFlying = nbttagcompound1->getBoolean("flying");
            allowFlying = nbttagcompound1->getBoolean("mayfly");
            depleteBuckets = nbttagcompound1->getBoolean("instabuild");
        }
        // Java 1.5.2 PlayerCapabilities.allowEdit. Adventure mode would take use of this
        allowEdit = true;
    }
};

} // namespace RevisionEngine
