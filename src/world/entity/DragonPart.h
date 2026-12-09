#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

class EntityDragonBase;

// Hit box part of the ender dragon that forwards hits.
class DragonPart : public Entity
{
public:
    DragonPart(EntityDragonBase* entitydragonbase, const char* s, float f, float f1);

    void entityInit() override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool canBeCollidedWith() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    bool isEntityEqual(Entity* entity) override;

    EntityDragonBase* entityDragonObj;
    std::string name;
};

} // namespace RevisionEngine
