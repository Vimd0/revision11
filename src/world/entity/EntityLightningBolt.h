#pragma once

#include "world/entity/EntityWeatherEffect.h"

namespace RevisionEngine
{

// Lightning strike effect that ignites blocks and entities.
class EntityLightningBolt : public EntityWeatherEffect
{
public:
    EntityLightningBolt(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool canBeCollidedWith() override;
    bool isInRangeToRenderVec3D(RevisionEngine::util::Vec3D* vec3d);

    int lightningState;
    std::int64_t boltVertex;

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    int boltLivingTime;
};

} // namespace RevisionEngine
